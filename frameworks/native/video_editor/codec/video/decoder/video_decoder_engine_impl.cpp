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
#include <cstdint>
#include <native_avcodec_audiodecoder.h>
#include "media_log.h"
#include "video_decoder_engine_impl.h"

namespace OHOS {
namespace Media {

constexpr int32_t PCM_DATA_MAX_WAIT_TIME = 2; // second

namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_VIDEOEDITOR, "VideoEditorDecode"};
}

VideoDecoderEngineImpl::VideoDecoderEngineImpl(uint64_t id, int fd, std::weak_ptr<VideoDecodeCallback> cb)
    : id_(id), fd_(fd), cb_(cb)
{
    logTag_ = "video-decoder-engine-" + std::to_string(id);
    MEDIA_LOGI("[%{public}s] construct, file fd: %{public}d.", logTag_.c_str(), fd_);
}

VideoDecoderEngineImpl::~VideoDecoderEngineImpl()
{
    MEDIA_LOGI("[%{public}s] destruct, file fd: %{public}d.", logTag_.c_str(), fd_);
}

uint64_t VideoDecoderEngineImpl::GetId() const
{
    return id_;
}

VEFError VideoDecoderEngineImpl::Init()
{
    MEDIA_LOGI("[%{public}s] init.", logTag_.c_str());
    VEFError error = InitDeMuxer();
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] init demuxer failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }
    error = InitDecoder();
    f (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] init decoder failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }
    MEDIA_LOGI("[%{public}s] init success.", logTag_.c_str());
    return VEFError::ERR_OK;
}

VEFError VideoDecoderEngineImpl::SetNativeWindow(OHNativeWindow* surfaceWindow)
{
    return decoder_->SetNativeWindow(surfaceWindow);
}

OH_AVFormat* VideoDecoderEngineImpl::GetVideoFormat()
{
    return deMuxer_->GetVideoFormat();
}

OH_AVFormat* VideoDecoderEngineImpl::GetAudioFormat()
{
    return deMuxer_->GetAudioFormat();
}

VEFError VideoDecoderEngineImpl::StartDecode()
{
    audioDecoder_->Start();
    return decoder_->Start();
}

VEFError VideoDecoderEngineImpl::StopDecode()
{
    audioDecoder_->Stop();
    return decoder_->Stop();
}

VEFError VideoDecoderEngineImpl::InitDeMuxer()
{
    MEDIA_LOGI("[%{public}s] init deMuxer.", logTag_.c_str());
    deMuxer_ = std::make_shared<VideoDeMuxer>(id_, fd_);
    if (deMuxer_ == nullptr) {
        MEDIA_LOGE("[%{public}s] create deMuxer object failed.", logTag_.c_str());
        return VEFError::ERR_OOM;
    }
    VEFError error = deMuxer_->Init();
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] init video deMuxer object failed with error: %{public}d.", logTag_.c_str(), error);
        return error;
    }

    auto videoFormat = deMuxer_->GetVideoFormat();
    if (videoFormat == nullptr) {
        MEDIA_LOGE("[%{public}s] get video format from deMuxer failed.", logTag_.c_str());
        return VEFError::ERR_INTERNAL_ERROR;
    }

    MEDIA_LOGI("[%{public}s] init deMuxer success.", logTag_.c_str());
    return VEFError::ERR_OK;
}

VEFError VideoDecoderEngineImpl::InitDecoder()
{
    std::function packetReader = [&](OH_AVCodec* codec, OH_AVMemory* data, OH_AVCodecBufferAttr* attr) -> VEFError {
        return ReadPacket(data, attr);
    };

    decoder_ = std::make_shared<VideoDecoder>(id_, packetReader, this);
    if (decoder_ == nullptr) {
        MEDIA_LOGE("[%{public}s] create decoder object failed.", logTag_.c_str());
        return VEFError::ERR_OOM;
    }
    auto videoFormat = deMuxer_->GetVideoFormat();
    if (videoFormat == nullptr) {
        MEDIA_LOGE("[%{public}s] init decoder failed, get video format from deMuxer failed.", logTag_.c_str());
        decoder_ = nullptr;
        return VEFError::ERR_INTERNAL_ERROR;
    }
    VEFError error = decoder_->Init(videoFormat);
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] init decoder failed with error: %{public}d.", logTag_.c_str(), error);
        decoder_ = nullptr;
        return error;
    }
    return InitAudioDecoder();
}

VEFError VideoDecoderEngineImpl::InitAudioDecoder()
{
    auto audioFormat = deMuxer_->GetAudioFormat();
    if (audioFormat == nullptr) {
        OnDecodeResult(CodecResult::SUCCESS);
        return VEFError::ERR_OK; // 不处理音频
    }

    std::function packetReader = [&](OH_AVCodec* codec, OH_AVMemory* data, OH_AVCodecBufferAttr* attr) -> VEFError {
        return ReadAudioPacket(data, attr);
    };

    std::function onDataOutput = [&](OH_AVCodec* codec, uint32_t index, OH_AVMemory* data, OH_AVCodecBufferAttr* attr)
        -> VEFError {
        return OnAudioDecodeOutput(codec, index, data, attr);
    };

    audioDecoder_ = std::make_shared<AudioDecoder>(id_, packetReader, onDataOutput);
    if (audioDecoder_ == nullptr) {
        MEDIA_LOGE("[%{public}s] create audio decoder object failed.", logTag_.c_str());
        audioDecoder_ = nullptr;
        return VEFError::ERR_OOM;
    }

    OH_AVFormat* format = OH_AVFormat_Create();
    if (!format) {
        MEDIA_LOGE("[%{public}s] OH_AVFormat_Create failed.", logTag_.c_str());
        return VEFError::ERR_OOM;
    }

    OH_AVFormat_Copy(format, audioFormat);

    // 由于OHNative支持的采样格式有限，优先采样SAMPLE_S16LE，不同采样格式内部会实现转换
    OH_AVFormat_SetIntValue(format, OH_MD_KEY_AUDIO_SAMPLE_FORMAT, SAMPLE_S16LE);

    VEFError error = audioDecoder_->Init(format);
    if (error != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] init audio decoder failed with error: %{public}d.", logTag_.c_str(), error);
        audioDecoder_ = nullptr;
        return error;
    }

    return VEFError::ERR_OK;
}

VEFError VideoDecoderEngineImpl::ReadPacket(OH_AVMemory* packet, OH_AVCodecBufferAttr* attr)
{
    auto ret = deMuxer_->ReadVideoData(packet, attr);
    if (ret != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] video packets read failed, ret=%{public}d, flags=%{public}d.", logTag_.c_str(), ret,
            attr->flags);
        return ret;
    }
    if ((attr->flags & AVCODEC_BUFFER_FLAGS_EOS) == AVCODEC_BUFFER_FLAGS_EOS) {
        MEDIA_LOGI("[%{public}s] decode video input eof, flags=%{public}d", logTag_.c_str(), attr->flags);
    }
    MEDIA_LOGD("[%{public}s] video packets read pts %{public}ld", logTag_.c_str(), attr->pts);
    return VEFError::ERR_OK;
}

VEFError VideoDecoderEngineImpl::ReadAudioPacket(OH_AVMemory* packet, OH_AVCodecBufferAttr* attr)
{
    {
        std::unique_lock<std::mutex> lk(pcmDataMutex_);
        auto cvRet = pcmDataProducerCV_.wait_for(lk, std::chrono::seconds(PCM_DATA_MAX_WAIT_TIME), [&] () {
            return pcmDataByteSize_ < (int64_t)(pcmDataMaxByteSize_);
        });
        if (!cvRet) {
            MEDIA_LOGE("[%{public}s] read audio packet failed.", logTag_.c_str());
            return VEFError::ERR_INTERNAL_ERROR;
        }
    }

    auto ret = deMuxer_->ReadAudioData(packet, attr);
    if (ret != VEFError::ERR_OK) {
        MEDIA_LOGE("[%{public}s] audio packets read failed, ret=%{public}d, flags=%{public}d.", logTag_.c_str(), ret,
            attr->flags);
        return ret;
    }
    if ((attr->flags & AVCODEC_BUFFER_FLAGS_EOS) == AVCODEC_BUFFER_FLAGS_EOS) {
        MEDIA_LOGI("[%{public}s] decode audio input eof, flags=%{public}d", logTag_.c_str(), attr->flags);
    }
    MEDIA_LOGD("[%{public}s] audio packets read pts %{public}ld", logTag_.c_str(), attr->pts);
    return VEFError::ERR_OK;
}

VEFError VideoDecoderEngineImpl::TakePcmData(int64_t pts, std::list<PcmData>& data)
{
    std::unique_lock<std::mutex> lk(pcmDataMutex_);
    
    bool cvRet = pcmDataConsumerCV_.wait_for(lk, std::chrono::seconds(PCM_DATA_MAX_WAIT_TIME), [&] () {
        for (auto itr = pcmDataList_.begin(); itr != pcmDataList_.end(); ++itr) {
            if (pts >= itr->pts || (itr->flags & AVCODEC_BUFFER_FLAGS_EOS) == AVCODEC_BUFFER_FLAGS_EOS) {
                return true;
            }
        }
        return false;
    });
    if (!cvRet) {
        MEDIA_LOGE("[%{public}s] take pcm data failed, pts=%{public}ld.", logTag_.c_str(), pts);
        return VEFError::ERR_INTERNAL_ERROR;
    }

    bool needNotify = false;
    auto iter = pcmDataList_.begin();
    while (iter != pcmDataList_.end()) {
        if ((iter->flags & AVCODEC_BUFFER_FLAGS_EOS) == AVCODEC_BUFFER_FLAGS_EOS) {
            data.push_back(*iter);
            break;
        }

        if (pts >= (*iter).pts) {
            pcmDataByteSize_ -= (int64_t)((*iter).data.size());
            auto nextItr = std::next(iter);
            data.splice(data.end(), pcmDataList_, iter);
            iter = nextItr;
            needNotify = true;
        } else {
            break;
        }
    }

    if (needNotify) {
        pcmDataProducerCV_.notify_all();
    }

    return VEFError::ERR_OK;
}

VEFError VideoDecoderEngineImpl::OnAudioDecodeOutput(OH_AVCodec *codec, uint32_t index, OH_AVMemory* data,
    OH_AVCodecBufferAttr* attr)
{
    {
        std::lock_guard<std::Mutex> lk(pcmDataMutex_);
        std::vector<uint8_t> pcmData;
        pcmData.reserve(attr->size);
        uint8_t* rawData = OH_AVMemory_GetAddr(data) + attr->offset;
        std::copy(rawData, rawData + attr->size, std::back_inserter(pcmData));
        pcmDataList_.emplace_back(PcmData { pcmData, attr->pts, attr->flags });

        pcmDataByteSize_ += (int64_t)attr->size;
        pcmDataConsumerCV_.notify_all();

        OH_AudioDecoder_FreeOutputData(codec, index);
    }
    if ((attr->flags & AVCODEC_BUFFER_FLAGS_EOS) == AVCODEC_BUFFER_FLAGS_EOS) {
        MEDIA_LOGI("[%{public}s] audio decode output eof", logTag_.c_str());
        pcmDataList_.emplace_back(PcmData{ { }, attr->pts, attr->flags});
        pcmDataConsumerCV_.notify_all();
        OnDecodeResult(CodecResult::SUCCESS);
    }

    return VEFError::ERR_OK;
}

void VideoDecoderEngineImpl::OnDecodeFrame(uint64_t pts)
{
    auto cbPtr = cb_.lock();
    if (cbPtr == nullptr) {
        MEDIA_LOGE("[%{public}s] OnDecodeFrame[pts= %{public}" PRIu64 "], but callback is expired.",
            logTag_.c_str(), pts);
        return;
    }
    cbPtr->OnDecodeFrame(pts);
}

void VideoDecoderEngineImpl::OnDecodeResult(CodecResult result)
{
    bool done = false;
    {
        std::unique_lock<std::mutex> lk(streamFinishMutex_);
        finishedTime++;
        done = finishedTime >= 2; // 2：音视频两路流
    }
    if (done) {
        auto cbPtr = cb_.lock();
        if (cbPtr == nullptr) {
            MEDIA_LOGE("[%{public}s] finish decode, but cb is expired.", logTag_.c_str());
            return;
        }
        cbPtr->OnDecodeResult(result);
    }
}

} // namespace Media
} // namespace OHOS
