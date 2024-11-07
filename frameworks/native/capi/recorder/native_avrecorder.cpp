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

#include "avrecorder.h"
#include <mutex>
#include <shared_mutex>
#include "meta/meta.h"
#include "media_log.h"
#include "media_errors.h"
#include "native_player_magic.h"
#include "av_common.h"
#include "string_ex.h"
#include "surface_utils.h"
#include "native_window.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_RECORDER, "NativeAVRecorder" };
}

using namespace OHOS;
using namespace OHOS::Media;

int32_t videoSourceID_ = -1;
int32_t audioSourceID_ = -1;
int32_t metaSourceID_ = -1;

OH_AVErrCode SetProfile(OH_AVRecorder *recorder, OH_AVRecorder_Config *config);
OH_AVErrCode ConfigureURL(OH_AVRecorder *recorder, OH_AVRecorder_Config *config);
OH_AVErrCode Configure(OH_AVRecorder *recorder, OH_AVRecorder_Config *config);

struct RecorderObject : public OH_AVRecorder {
    explicit RecorderObject(const std::shared_ptr<Recorder>& recorder)
        : recorder_(recorder) {}
    ~RecorderObject() = default;

    const std::shared_ptr<Recorder> recorder_ = nullptr;
    std::atomic<bool> isReleased_ = false;
};

OH_AVRecorder* OH_AVRecorder_Create(void)
{
    std::shared_ptr<Recorder> recorder = RecorderFactory::CreateRecorder();
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, nullptr, "failed to RecorderFactory::CreateRecorder");
    struct RecorderObject *recorderObj = new (std::nothrow) RecorderObject(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj != nullptr, nullptr, "failed to new RecorderObject");
    MEDIA_LOGI("0x%{public}06" PRIXPTR " OH_Recorder_Create", FAKE_POINTER(recorderObj));
    return recorderObj;
}

OH_AVErrCode OH_AVRecorder_Prepare(OH_AVRecorder *recorder, OH_AVRecorder_Config *config)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj != nullptr, AV_ERR_INVALID_VAL, "recorderObj is nullptr");
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");
    int32_t ret = Configure(recorder, config);
    ret = recorderObj->recorder_->Prepare();
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "recorder Prepare failed");
    return AV_ERR_OK;
}

OH_AVErrCode SetProfile(OH_AVRecorder *recorder, OH_AVRecorder_Config *config)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj != nullptr, AV_ERR_INVALID_VAL, "recorderObj is nullptr");
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");

    OutputFormatType outputFormat = static_cast<OutputFormatType>(config->profile.fileFormat);
    int32_t ret = recorderObj->recorder_->SetOutputFormat(outputFormat);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set output format failed!");

    ret = recorderObj->recorder_->SetAudioEncodingBitRate(audioSourceID_, config->profile.audioBitrate);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set audio encoding bitrate failed!");

    ret = recorderObj->recorder_->SetAudioChannels(audioSourceID_, config->profile.audioChannels);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set audio channels failed!");

    AudioCodecFormat audioCodec_ = static_cast<AudioCodecFormat>(config->profile.audioCodec);
    ret = recorderObj->recorder_->SetAudioEncoder(audioSourceID_, audioCodec_);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set audio encoder failed!");

    ret = recorderObj->recorder_->SetAudioSampleRate(audioSourceID_, config->profile.audioSampleRate);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set audio sample rate failed!");

    ret = recorderObj->recorder_->SetVideoEncodingBitRate(videoSourceID_, config->profile.videoBitrate);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set video encoding bitrate failed!");

    VideoCodecFormat videoCodec_ = static_cast<VideoCodecFormat>(config->profile.videoCodec);
    ret = recorderObj->recorder_->SetVideoEncoder(videoSourceID_, videoCodec_);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set video encoder failed!");

    ret = recorderObj->recorder_->SetVideoSize(videoSourceID_, config->profile.videoFrameWidth,
        config->profile.videoFrameHeight);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set video size failed!");

    ret = recorderObj->recorder_->SetVideoFrameRate(videoSourceID_, config->profile.videoFrameRate);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set video frame rate failed!");

    config->profile.isHdr = false;
    ret = recorderObj->recorder_->SetVideoIsHdr(videoSourceID_, config->profile.isHdr);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "Set video IsHdr failed!");

    config->profile.enableTemporalScale = false;
    ret = recorderObj->recorder_->SetVideoEnableTemporalScale(videoSourceID_, config->profile.enableTemporalScale);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "SetVideoEnableTemporalScale failed!");

    return AV_ERR_OK;
}

OH_AVErrCode Configure(OH_AVRecorder *recorder, OH_AVRecorder_Config *config)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj != nullptr, AV_ERR_INVALID_VAL, "recorderObj is nullptr");
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");

    AudioSourceType audioSourceType_ = static_cast<AudioSourceType>(config->audioSourceType);
    int32_t ret = recorderObj->recorder_->SetAudioSource(audioSourceType_, audioSourceID_);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL,
        "The audio parameter is not supported. Please check the type and range.");

    VideoSourceType videoSourceType_ = static_cast<VideoSourceType>(config->videoSourceType);
    ret = recorderObj->recorder_->SetVideoSource(videoSourceType_, videoSourceID_);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL,
        "The video parameter is not supported. Please check the type and range.");

    OH_AVErrCode err = SetProfile(recorder, config);
    CHECK_AND_RETURN_RET_LOG(err == AV_ERR_OK, AV_ERR_INVALID_VAL, "SetProfile failed!");

    int32_t videoOrientation = static_cast<int32_t>(std::stoi(config->metadata.videoOrientation));
    recorderObj->recorder_->SetOrientationHint(videoOrientation);
    recorderObj->recorder_->SetLocation(config->metadata.location.latitude, config->metadata.location.longitude);

    err = ConfigureURL(recorder, config);
    CHECK_AND_RETURN_RET_LOG(err == AV_ERR_OK, AV_ERR_INVALID_VAL, "ConfigureURL failed!");

    return AV_ERR_OK;
}

OH_AVErrCode ConfigureURL(OH_AVRecorder *recorder, OH_AVRecorder_Config *config)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj != nullptr, AV_ERR_INVALID_VAL, "recorderObj is nullptr");
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");

    int32_t ret;
    FileGenerationMode fileGenerationMode_ = static_cast<FileGenerationMode>(config->fileGenerationMode);
    std::string url_ = std::string(config->url);
    if (fileGenerationMode_ == FileGenerationMode::AUTO_CREATE_CAMERA_SCENE) {
        ret = recorderObj->recorder_->SetFileGenerationMode(fileGenerationMode_);
        CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "SetFileGenerationMode failed!");
    }
    else {
        ret = MSERR_PARAMETER_VERIFICATION_FAILED;
        const std::string fdHead = "fd://";
        CHECK_AND_RETURN_RET_LOG(url_.find(fdHead) != std::string::npos, AV_ERR_INVALID_VAL, "url wrong!");

        int32_t fd = -1;
        std::string inputFd = url_.substr(fdHead.size());
        CHECK_AND_RETURN_RET_LOG(StrToInt(inputFd, fd) == true && fd >= 0, AV_ERR_INVALID_VAL, "url wrong!");

        ret = recorderObj->recorder_->SetOutputFile(fd);
        CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "SetOutputFile failed!");
    }

    return AV_ERR_OK;
}

Location ConvertToLocation(const OH_AVRecorder_Location &ohLocation)
{
    Location location;
    location.latitude = static_cast<float>(ohLocation.latitude);
    location.longitude = static_cast<float>(ohLocation.longitude);
    return location;
}

OH_AVErrCode OH_AVRecorder_GetAVRecorderConfig(OH_AVRecorder *recorder, OH_AVRecorder_Config **config)
{

    ConfigMap configMap;
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    recorderObj->recorder_->GetAVRecorderConfig(configMap);

    OH_AVRecorder_Location ohlocation;
    Location location = ConvertToLocation(ohlocation);
    recorderObj->recorder_->GetLocation(location);

    *config = new OH_AVRecorder_Config();
    (*config)->profile.audioBitrate = configMap["audioBitrate"];
    (*config)->profile.audioChannels = configMap["audioChannels"];
    (*config)->profile.audioCodec = static_cast<OH_AVRecorder_CodecMimeType>(configMap["audioCodec"]);
    (*config)->profile.audioSampleRate = configMap["audioSampleRate"];
    (*config)->profile.fileFormat = static_cast<OH_AVRecorder_ContainerFormatType>(configMap["fileFormat"]);
    (*config)->profile.videoBitrate = configMap["videoBitrate"];
    (*config)->profile.videoCodec = static_cast<OH_AVRecorder_CodecMimeType>(configMap["videoCodec"]);
    (*config)->profile.videoFrameHeight = configMap["videoFrameHeight"];
    (*config)->profile.videoFrameWidth = configMap["videoFrameWidth"];
    (*config)->profile.videoFrameRate = configMap["videoFrameRate"];

    (*config)->audioSourceType = static_cast<OH_AVRecorder_AudioSourceType>(configMap["audioSourceType"]);
    (*config)->videoSourceType = static_cast<OH_AVRecorder_VideoSourceType>(configMap["videoSourceType"]);

    const std::string fdHead = "fd://";
    (*config)->url = strdup((fdHead + std::to_string(configMap["url"])).c_str());

    std::string rotationStr = std::to_string(configMap["rotation"]);
    (*config)->metadata.videoOrientation = new char[rotationStr.length() + 1];
    for (size_t i = 0; i < rotationStr.length(); ++i) {
        (*config)->metadata.videoOrientation[i] = rotationStr[i];
    }
    (*config)->metadata.videoOrientation[rotationStr.length()] = '\0';

    (*config)->metadata.location.latitude = location.latitude;
    (*config)->metadata.location.longitude = location.longitude;

    return AV_ERR_OK;
}

OH_AVErrCode OH_AVRecorder_GetInputSurface(OH_AVRecorder *recorder, OHNativeWindow **window)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "recorder is nullptr!");
    CHECK_AND_RETURN_RET_LOG(window != nullptr, AV_ERR_INVALID_VAL, "window pointer is nullptr!");

    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");

    sptr<OHOS::Surface> surface = recorderObj->recorder_->GetSurface(videoSourceID_);
    (*window) = CreateNativeWindowFromSurface(&surface);
    CHECK_AND_RETURN_RET_LOG((*window)->surface != nullptr, AV_ERR_INVALID_VAL, "Failed to get surface from recorder");

    SurfaceError error = SurfaceUtils::GetInstance()->Add((*window)->surface->GetUniqueId(), (*window)->surface);
    CHECK_AND_RETURN_RET_LOG(error == SURFACE_ERROR_OK, AV_ERR_INVALID_VAL, "failed to AddSurface");

    return AV_ERR_OK;
}

OH_AVErrCode OH_AVRecorder_UpdateRotation(OH_AVRecorder *recorder, int32_t rotation)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");
    recorderObj->recorder_->SetOrientationHint(rotation);
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVRecorder_Start(OH_AVRecorder *recorder)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");
    int32_t ret = recorderObj->recorder_->Start();
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_OPERATE_NOT_PERMIT, "StartRecorder failed!");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVRecorder_Pause(OH_AVRecorder *recorder)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");
    int32_t ret = recorderObj->recorder_->Pause();
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "recorder Pause failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVRecorder_Resume(OH_AVRecorder *recorder)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");
    int32_t ret = recorderObj->recorder_->Resume();
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "recorder Resume failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVRecorder_Stop(OH_AVRecorder *recorder)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");
    bool block = false;
    int32_t ret = recorderObj->recorder_->Stop(block);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "recorder Stop failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVRecorder_Reset(OH_AVRecorder *recorder)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");
    int32_t ret = recorderObj->recorder_->Reset();
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "recorder Reset failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVRecorder_Release(OH_AVRecorder *recorder)
{
    CHECK_AND_RETURN_RET_LOG(recorder != nullptr, AV_ERR_INVALID_VAL, "input recorder is nullptr!");
    struct RecorderObject *recorderObj = reinterpret_cast<RecorderObject *>(recorder);
    CHECK_AND_RETURN_RET_LOG(recorderObj->recorder_ != nullptr, AV_ERR_INVALID_VAL, "recorder_ is null");
    CHECK_AND_RETURN_RET_LOG(!recorderObj->isReleased_.load(), AV_ERR_OK, "recorder alreay isReleased");
    int32_t ret = recorderObj->recorder_->Release();
    recorderObj->isReleased_.store(true);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "recorder Release failed");
    MEDIA_LOGI("0x%{public}06" PRIXPTR " OH_AVRecorder_Release", FAKE_POINTER(recorderObj));
    return AV_ERR_OK;
}
