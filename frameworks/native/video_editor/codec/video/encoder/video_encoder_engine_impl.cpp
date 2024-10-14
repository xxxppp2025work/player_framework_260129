/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "media_log.h"
#include "codec/video/encoder/video_encoder_engine_impl.h"
#include <native_avcodec_audioencoder.h>
#include <native_avcodec_videoencoder.h>
#include <native_avcodec_videodecoder.h>
#include "render/graphics/graphics_render_engine.h"
#include "securec.h"
#include "util/security_check.h"

namespace OHOS {
namespace Media {
constexpr int32_t PCM_DATA_MAX_WAIT_TIME = 2;

namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_VIDEOEDITOR, "VideoEditorEncode"};
}

VideoEncoderEngineImpl::VideoEncoderEngineImpl(uint64_t id, int fd, std::weak_ptr<VideoEncodeCallback> cb)
    : id_(id), fd_(fd), cb_(cb)
{
    logTag_ = "video-encoder-engine-" + std::to_string(id_);
    MEDIA_LOGI("[%{public}s] construct, file fd: %{public}d.", logTag_.c_str(), fd_);
}

VideoEncoderEngineImpl::~VideoEncoderEngineImpl()
{
    MEDIA_LOGI("[%{public}s] destruct, file fd: %{public}d.", logTag_.c_str(), fd_);
}

uint64_t VideoEncoderEngineImpl::GetId() const
{
    return id_;
}

VEFError VideoEncoderEngineImpl::InitAudioEncoder(OH_AVFormat* audioFormat)
{
    if (audioFormat == nullptr) {
        MEDIA_LOGW("[%{public}s] audio encoder disable.", logTag_.c_str());
        OnEncodeResult(CodecResult::SUCCESS);
        return VEFError::ERR_OK;
    }

    std::function packetReader = [&](OH_AVCodec *codec, OH_AVMemory* data, OH_AVCodecBufferAttr* attr) -> VEFError {
        return ReadAudioPacket(data, attr);
    };

    std::function onDataOutput = [&](OH_AVCodec* codec, uint32_t index, OH_AVMemory* data, OH_AVCodecBufferAttr* attr)
        -> VEFError {
        return OnAudioEncodeOutput(codec, index, data, attr);
    };

    audioEncoder_ = std::make_shared<AudioEncoder>(id_, packetReader, onDataOutput);
    auto error = muxer_->AddAudioTrack(audioFormat);
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] add audio track to muxer failed with error: %{public}d.", logTag_.c_str(), error);
        UnInit();
        return error;
    }
    OH_AVFormat* format = OH_AVFormat_Create();
    if (!format) {
        MEDIA_LOGE("[%{public}s] OH_AVFormat_Create failed.", logTag_.c_str());
        return VEFError::ERR_OOM;
    }

    OH_AVFormat_Copy(format, audioFormat);

    // 由于OHNative支持的采样格式有限，优先采样SAMPLE_S16LE，不同采样格式内部会实现转换
    OH_AVFormat_SetIntValue(format, OH_MD_KEY_AUDIO_SAMPLE_FORMAT, SAMPLE_S16LE);

    error = audioEncoder_->Init(format);
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] init audio encoder failed with error: %{public}d.", logTag_.c_str(), error);
        audioEncoder_ = nullptr;
        return error;
    }

    MEDIA_LOGI("[%{public}s] init audio success.", logTag_.c_str());
    return VEFError::ERR_OK;
}

VEFError VideoEncoderEngineImpl::Init(OH_AVFormat* videoFormat, OH_AVFormat* audioFormat)
{
    MEDIA_LOGI("[%{public}s] init.", logTag_.c_str());
    if (videoFormat == nullptr) {
        MEDIA_LOGE("[%{public}s] init failed, the parameter videoFormat is nullptr.", logTag_.c_str());
        return VEFError::ERR_INTERNAL_ERROR;
    }
    std::function onOutputData = [&](OH_AVMemory* data, OH_AVCodecBufferAttr* attr) {
        OnVideoNewOutputDataCallBack(data, attr);
    };

    encoder_ = std::make_shared<VideoEncoder>(id_, onOutputData);
    if (encoder_ == nullptr) {
        MEDIA_LOGE("[%{public}s] create video encoder failed.", logTag_.c_str());
        UnInit();
        return VEFError::ERR_INTERNAL_ERROR;
    }
    VEFError error = encoder_->Init(videoFormat);
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] init video encoder object failed with error: %{public}d.", logTag_.c_str(), error);
        UnInit();
        return error;
    }
    MEDIA_LOGI("[%{public}s] init video encoder object success.", logTag_.c_str());
    muxer_ = std::make_shared<VideoMuxer>(id_, fd_);
    error = muxer_->Init(AV_OUTPUT_FORMAT_MPEG_4);
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] init video muxer object failed with error: %{public}d.", logTag_.c_str(), error);
        UnInit();
        return error;
    }
    error = muxer_->AddVideoTrack(videoFormat);
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] add video track to muxer failed with error: %{public}d.", logTag_.c_str(), error);
        UnInit();
        return error;
    }

    MEDIA_LOGI("[%{public}s] init video success.", logTag_.c_str());
    return InitAudioEncoder(audioFormat);
}

void VideoEncoderEngineImpl::UnInit()
{
    MEDIA_LOGI("[%{public}s] uninit.", logTag_.c_str());
    if (encoder_ != nullptr) {
        MEDIA_LOGI("[%{public}s] uninit encoder.", logTag_.c_str());
        encoder_ = nullptr;
    }
    if (audioEncoder_ != nullptr) {
        MEDIA_LOGI("[%{public}s] uninit audio encoder.", logTag_.c_str());
        audioEncoder_ = nullptr;
    }
    if (muxer_ != nullptr) {
        MEDIA_LOGI("[%{public}s] uninit muxer.", logTag_.c_str());
        muxer_ = nullptr;
    }
    MEDIA_LOGI("[%{public}s] uninit finish.", logTag_.c_str());
}

OHNativeWindow* VideoEncoderEngineImpl::GetEncoderNativeWindow()
{
    return encoder_->GetOHNativeWindow();
}

VEFError VideoEncoderEngineImpl::StartEncode()
{
    MEDIA_LOGI("[%{public}s] start encode.", logTag_.c_str());
    VEFError error = muxer_->Start();
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] start muxer failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }
    error = encoder_->Start();
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] start encoder failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }
    error = audioEncoder_->Start();
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] start audio encoder failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }
    MEDIA_LOGI("[%{public}s] start encode engine success.", logTag_.c_str());
    return VEFError::ERR_OK;
}

VEFError VideoEncoderEngineImpl::StopEncode()
{
    MEDIA_LOGI("[%{public}s] stop encode.", logTag_.c_str());
    VEFError error = audioEncoder_->Stop();
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] stop audio encoder failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }

    error = encoder_->Stop();
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] stop encoder failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }
    error = muxer_->Stop();
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] stop muxer failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }
    MEDIA_LOGI("[%{public}s] stop encode finish.", logTag_.c_str());
    return VEFError::ERR_OK;
}

void VideoEncoderEngineImpl::OnEncodeResult(CodecResult result)
{
    bool done = false;
    {
        std::unique_lock<std::mutex> lk(streamFinishMutex_);
        finishedTime++;
        done = finishedTime >= 2; // 2: 音视频两路流
    }
    if (done) {
        auto cbPtr = cb_.lock();
        if (cbPtr == nullptr) {
            MEDIA_LOGE("[%{public}s] OnEncodeResult, but cb is expired.", logTag_.c_str());
            return;
        }
        cbPtr->OnEncodeResult(result);
    }
}

void VideoEncoderEngineImpl::OnVideoNewOutputDataCallBack(OH_AVMemory* data, OH_AVCodecBufferAttr* attr)
{
    if (data == nullptr || attr == nullptr) {
        MEDIA_LOGE("[%{public}s] invalid parameter, data or attr is nullptr.", logTag_.c_str());
        return;
    }
    MEDIA_LOGI("[%{public}s] OnVideoNewOutputDataCallBack packet pts: %{public}ld flag: %{public}u", logTag_.c_str(),
        attr->pts, attr->flags);
    muxer_->WriteVideoData(data, attr);
    auto cbPtr = cb_.lock();
    if (cbPtr == nullptr) {
        MEDIA_LOGE("[%{public}s] OnVideoNewOutputDataCallBack, but cb is expired.", logTag_.c_str());
        return;
    }
    cbPtr->OnEncodeFrame(attr->pts);
    if ((attr->flags & AVCODEC_BUFFER_FLAGS_EOS) == AVCODEC_BUFFER_FLAGS_EOS) {
        MEDIA_LOGI("[%{public}s] encode video output eof.", logTag_.c_str());
        OnEncodeResult(CodecResult::SUCCESS);
    }
}

void VideoEncoderEngineImpl::FinishEncode()
{
    MEDIA_LOGI("[%{public}s] finish encode.", logTag_.c_str());
    audioEncoder_->Finish();
    auto cbPtr = cb_.lock();
    if (cbPtr == nullptr) {
        MEDIA_LOGE("[%{public}s] finish encode, but cb is expired.", logTag_.c_str());
        return;
    }
    cbPtr->OnEncodeResult(CodecResult::SUCCESS);
}

void VideoEncoderEngineImpl::SendEOF()
{
    MEDIA_LOGI("[%{public}s] send eof.", logTag_.c_str());
    encoder_->SendEOF();
}

VEFError VideoEncoderEngineImpl::ReadAudioPacket(OH_AVMemory* packet, OH_AVCodecBufferAttr* attr)
{
    std::list<PcmData> pcmData;
    {
        std::unique_lock<std::mutex> lk(pcmDataMutex_);
        auto cvRet = pcmDataConsumerCV_.wait_for(lk, std::chrono::seconds(PCM_DATA_MAX_WAIT_TIME), [&] () {
            return pcmDataList_.size() > 0;
        });
        if (!cvRet) {
            MEDIA_LOGE("[%{public}s] read audio packet failed.", logTag_.c_str());
            return VEFError::ERR_INTERNAL_ERROR;
        }
        pcmData.splice(pcmData.end(), pcmDataList_, pcmDataList_.begin());
        pcmDataByteSize_ -= pcmData.back().data.size();
        pcmDataProducerCV_.notify_all();
    }

    for (auto& data : pcmData) {
        attr->size = data.data.size();
        attr->flags = data.flags;
        attr->pts = data.pts;
        attr->offset = 0;
        if (attr->size > 0) {
            if (EOK != memcpy_s(OH_AVMemory_GetAddr(packet), OH_AVMemory_GetSize(packet), &data.data[0], attr->size)) {
                MEDIA_LOGE("[%{public}s] memcpy failed, len=%{public}d", logTag_.c_str(), attr->size);
                return VEFError::ERR_INTERNAL_ERROR;
            }
        } else {
            if ((attr->flags & AVCODEC_BUFFER_FLAGS_EOS) == AVCODEC_BUFFER_FLAGS_EOS) {
                MEDIA_LOGI("[%{public}s] audio encode input eof.", logTag_.c_str());
            }
        }
    }
    return VEFError::ERR_OK;
}

VEFError VideoEncoderEngineImpl::OnAudioEncodeOutput(OH_AVCodec *codec, uint32_t index, OH_AVMemory* data,
    OH_AVCodecBufferAttr* attr)
{
    if (codec == nullptr || data == nullptr || attr == nullptr) {
        MEDIA_LOGE("[%{public}s] invalid parameter, codec or data or attr is nullptr.", logTag_.c_str());
        return VEFError::ERR_INVALID_PARAM;
    }
    muxer_->WriteAudioData(data, attr);
    OH_AudioEncoder_FreeOutputData(codec, index);
    if ((attr->flags & AVCODEC_BUFFER_FLAGS_EOS) == AVCODEC_BUFFER_FLAGS_EOS) {
        MEDIA_LOGI("[%{public}s] audio encode output eof.", logTag_.c_str());
        OnEncodeResult(CodecResult::SUCCESS);
    }
    return VEFError::ERR_OK;
}

VEFError VideoEncoderEngineImpl::PutPcmData(std::list<PcmData>& data)
{
    std::unique_lock<std::mutex> lk(pcmDataMutex_);
    auto cvRet = pcmDataProducerCV_.wait_for(lk, std::chrono::seconds(PCM_DATA_MAX_WAIT_TIME), [&] () {
        return pcmDataByteSize_ < (int64_t)(pcmDataMaxByteSize_);
    });
    if (!cvRet) {
        MEDIA_LOGE("[%{public}s] put audio pcm data failed.", logTag_.c_str());
        return VEFError::ERR_INTERNAL_ERROR;
    }
    pcmDataList_.splice(pcmDataList_.end(), data);
    pcmDataConsumerCV_.notify_all();
    return VEFError::ERR_OK;
}

} // namespace Media
} // namespace OHOS
