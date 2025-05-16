/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#include <uv.h>
#include "media_errors.h"
#include "scope_guard.h"
#include "media_log.h"
#include "avrecorder_callback_taihe.h"
#include "media_taihe_utils.h"
#include "media_library_comm_ani.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_RECORDER, "AVRecorderCallback"};
}

using namespace OHOS::Media;

namespace ANI {
namespace Media {
#ifdef SUPPORT_RECORDER_CREATE_FILE
const int32_t CAMERA_SHOT_TYPE = 1; // CameraShotType VIDEO
#endif
AVRecorderCallback::AVRecorderCallback()
{
    MEDIA_LOGI("0x%{public}06" PRIXPTR "Instances create", FAKE_POINTER(this));
}

AVRecorderCallback::~AVRecorderCallback()
{
    MEDIA_LOGI("0x%{public}06" PRIXPTR "Instances destroy", FAKE_POINTER(this));
}

void AVRecorderCallback::SendErrorCallback(int32_t errCode, const std::string &msg)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (refMap_.find(AVRecorderEvent::EVENT_ERROR) == refMap_.end()) {
        MEDIA_LOGW("can not find error callback!");
        return;
    }

    AVRecordTaiheCallback *cb = new(std::nothrow) AVRecordTaiheCallback();
    CHECK_AND_RETURN_LOG(cb != nullptr, "cb is nullptr");
    cb->autoRef = refMap_.at(AVRecorderEvent::EVENT_ERROR);
    cb->callbackName = AVRecorderEvent::EVENT_ERROR;
    cb->errorCode = errCode;
    cb->errorMsg = msg;
    auto task = [this, cb]() {
        this->OnTaiheErrorCallBack(cb);
    };
    mainHandler_->PostTask(task, "OnError", 0, OHOS::AppExecFwk::EventQueue::Priority::IMMEDIATE, {});
    
}

void AVRecorderCallback::OnTaiheErrorCallBack(AVRecordTaiheCallback *taiheCb) const
{
    std::string request = taiheCb->callbackName;
    do {
        MEDIA_LOGD("OnTaiheErrorCallBack is called");
        std::shared_ptr<AutoRef> errorRef = taiheCb->autoRef.lock();
        auto func = errorRef->callbackRef_;
        std::shared_ptr<taihe::callback<void(uintptr_t)>> cacheCallback =
                std::reinterpret_pointer_cast<taihe::callback<void(uintptr_t)>>(func);
        (*cacheCallback)(static_cast<uintptr_t>(taiheCb->errorCode));
    } while (0);
    delete taiheCb;
}

void AVRecorderCallback::SendStateCallback(const std::string &state, const OHOS::Media::StateChangeReason &reason)
{
    std::lock_guard<std::mutex> lock(mutex_);
    currentState_ = state;
    if (refMap_.find(AVRecorderEvent::EVENT_STATE_CHANGE) == refMap_.end()) {
        MEDIA_LOGW("can not find statechange callback!");
        return;
    }

    AVRecordTaiheCallback *cb = new(std::nothrow) AVRecordTaiheCallback();
    CHECK_AND_RETURN_LOG(cb != nullptr, "cb is nullptr");
    cb->autoRef = refMap_.at(AVRecorderEvent::EVENT_STATE_CHANGE);
    cb->callbackName = AVRecorderEvent::EVENT_STATE_CHANGE;
    cb->reason = reason;
    cb->state = state;

    auto task = [this, cb]() {
        this->OnTaiheStateCallBack(cb);
    };
    mainHandler_->PostTask(task, "OnStatechange", 0, OHOS::AppExecFwk::EventQueue::Priority::IMMEDIATE, {});
}

void AVRecorderCallback::OnTaiheStateCallBack(AVRecordTaiheCallback *taiheCb) const
{
    std::string request = taiheCb->callbackName;
    do {
        MEDIA_LOGD("OnTaiheStateCallBack is called");
        std::shared_ptr<AutoRef> stateChangeRef = taiheCb->autoRef.lock();
        CHECK_AND_BREAK_LOG(stateChangeRef != nullptr, "%{public}s AutoRef is nullptr", request.c_str());
        std::shared_ptr<taihe::callback<StateChangeCallback>> cacheCallback =
            std::reinterpret_pointer_cast<taihe::callback<StateChangeCallback>>(stateChangeRef->callbackRef_);
        ohos::multimedia::media::StateChangeReason::key_t key;
        MediaTaiheUtils::GetEnumKeyByValue<ohos::multimedia::media::StateChangeReason>(taiheCb->reason, key);
        (*cacheCallback)(taihe::string_view(taiheCb->state), ohos::multimedia::media::StateChangeReason(key));
    } while (0);
    delete taiheCb;
}

#ifdef SUPPORT_RECORDER_CREATE_FILE
void AVRecorderCallback::OnTaihePhotoAssertAvailableCallback(AVRecordTaiheCallback *taiheCb) const
{
    std::string request = taiheCb->callbackName;
    do {
        ani_env *env = new ani_env();
        std::shared_ptr<AutoRef> ref = taiheCb->autoRef.lock();
        auto func = ref->callbackRef_;
        std::shared_ptr<taihe::callback<void(uintptr_t)>> cacheCallback =
            std::reinterpret_pointer_cast<taihe::callback<void(uintptr_t)>>(func);
        ani_object aniObject = MediaLibraryCommAni::CreatePhotoAssetAni(env, taiheCb->uri, CAMERA_SHOT_TYPE);
        uintptr_t photoAssetPtr = reinterpret_cast<uintptr_t>(&aniObject);
        (*cacheCallback)(photoAssetPtr);
    } while (0);
    delete taiheCb;
}
#endif

void AVRecorderCallback::OnTaiheAudioCaptureChangeCallback(AVRecordTaiheCallback *taiheCb) const
{
    MEDIA_LOGI("AVRecorderCallback OnTaiheAudioCaptureChangeCallback is start");

    std::string request = taiheCb->callbackName;
    do {
        MEDIA_LOGD("OnTaiheAudioCaptureChangeCallback is called");
        std::shared_ptr<AutoRef> errorRef = taiheCb->autoRef.lock();
        auto func = errorRef->callbackRef_;

        ani_env *env = taihe::get_env();
        std::shared_ptr<AudioCaptureChangeInfoTaiheCallback> ChangeInfoJsCallback =
            std::make_shared<AudioCaptureChangeInfoTaiheCallback>(taiheCb->audioRecorderChangeInfo);
        ani_object aniObject = ChangeInfoJsCallback->GetTaiheResult(env);
        std::shared_ptr<taihe::callback<void(uintptr_t)>> cacheCallback =
            std::reinterpret_pointer_cast<taihe::callback<void(uintptr_t)>>(func);
        (*cacheCallback)(reinterpret_cast<uintptr_t>(aniObject));
    } while (0);
    delete taiheCb;
}

void AVRecorderCallback::SendAudioCaptureChangeCallback(const OHOS::Media::AudioRecorderChangeInfo
    &audioRecorderChangeInfo)
{
    MEDIA_LOGI("AVRecorderCallback SendAudioCaptureChangeCallback is start");
    std::lock_guard<std::mutex> lock(mutex_);
    if (refMap_.find(AVRecorderEvent::EVENT_AUDIO_CAPTURE_CHANGE) == refMap_.end()) {
        MEDIA_LOGW("can not find audioCaptureChange callback");
        return;
    }

    AVRecordTaiheCallback *cb = new(std::nothrow) AVRecordTaiheCallback();
    CHECK_AND_RETURN_LOG(cb != nullptr, "cb is nullptr");
    cb->autoRef = refMap_.at(AVRecorderEvent::EVENT_AUDIO_CAPTURE_CHANGE);
    cb->callbackName = AVRecorderEvent::EVENT_AUDIO_CAPTURE_CHANGE;
    cb->audioRecorderChangeInfo = audioRecorderChangeInfo;

    auto task = [this, cb]() {
        this->OnTaiheAudioCaptureChangeCallback(cb);
    };
    mainHandler_->PostTask(task, "OnAudioCapturerChange", 0, OHOS::AppExecFwk::EventQueue::Priority::IMMEDIATE, {});
}

void AVRecorderCallback::SendPhotoAssertAvailableCallback(const std::string &uri)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (refMap_.find(AVRecorderEvent::EVENT_PHOTO_ASSET_AVAILABLE) == refMap_.end()) {
        MEDIA_LOGW("can not find PhotoAssertAvailable callback");
        return;
    }

    AVRecordTaiheCallback *cb = new(std::nothrow) AVRecordTaiheCallback();
    CHECK_AND_RETURN_LOG(cb != nullptr, "cb is nullptr");
    cb->autoRef = refMap_.at(AVRecorderEvent::EVENT_PHOTO_ASSET_AVAILABLE);
    cb->callbackName = AVRecorderEvent::EVENT_PHOTO_ASSET_AVAILABLE;
    cb->uri = uri;
#ifdef SUPPORT_RECORDER_CREATE_FILE
    auto task = [this, cb]() {
        this->OnTaihePhotoAssertAvailableCallback(cb);
    };
    mainHandler_->PostTask(task, "OnPhotoAssetAvailable", 0, OHOS::AppExecFwk::EventQueue::Priority::IMMEDIATE, {});
#endif
}

void AVRecorderCallback::SaveCallbackReference(const std::string &name, std::weak_ptr<AutoRef> ref)
{
    std::lock_guard<std::mutex> lock(mutex_);
    refMap_[name] = ref;
    MEDIA_LOGI("Set callback type: %{public}s", name.c_str());
}

void AVRecorderCallback::CancelCallbackReference(const std::string &name)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto iter = refMap_.find(name);
    if (iter != refMap_.end()) {
        refMap_.erase(iter);
    }
    MEDIA_LOGI("Cancel callback type: %{public}s", name.c_str());
}

void AVRecorderCallback::ClearCallbackReference()
{
    std::lock_guard<std::mutex> lock(mutex_);
    refMap_.clear();
    MEDIA_LOGI("ClearCallback!");
}

std::string AVRecorderCallback::GetState()
{
    std::lock_guard<std::mutex> lock(mutex_);
    return currentState_;
}

void AVRecorderCallback::OnError(RecorderErrorType errorType, int32_t errCode)
{
    MEDIA_LOGI("OnError is called, name: %{public}d, error message: %{public}d", errorType, errCode);
    SendStateCallback(AVRecorderState::STATE_ERROR, OHOS::Media::StateChangeReason::BACKGROUND);
    if (errCode == MSERR_DATA_SOURCE_IO_ERROR) {
        SendErrorCallback(MSERR_EXT_API9_TIMEOUT,
            "The video input stream timed out. Please confirm that the input stream is normal.");
    } else if (errCode == MSERR_DATA_SOURCE_OBTAIN_MEM_ERROR) {
        SendErrorCallback(MSERR_EXT_API9_TIMEOUT,
            "Read data from audio timeout, please confirm whether the audio module is normal.");
    } else if (errCode == MSERR_DATA_SOURCE_ERROR_UNKNOWN) {
        SendErrorCallback(MSERR_EXT_API9_IO, "Video input data is abnormal."
            " Please confirm that the pts, width, height, size and other data are normal.");
    } else if (errCode == MSERR_AUD_INTERRUPT) {
        SendErrorCallback(MSERR_EXT_API9_AUDIO_INTERRUPTED,
            "Record failed by audio interrupt.");
    } else {
        SendErrorCallback(MSERR_EXT_API9_IO, "IO error happened.");
    }
}

void AVRecorderCallback::OnInfo(int32_t type, int32_t extra)
{
    MEDIA_LOGI("OnInfo() is called, type: %{public}d, extra: %{public}d", type, extra);
    if (type == RecorderInfoType::RECORDER_INFO_MAX_DURATION_REACHED) {
        MEDIA_LOGI("OnInfo() type = MAX_DURATION_REACHED, type: %{public}d, extra: %{public}d", type, extra);
        SendStateCallback(AVRecorderState::STATE_STOPPED, OHOS::Media::StateChangeReason::BACKGROUND);
    }
}

void AVRecorderCallback::OnAudioCaptureChange(const OHOS::Media::AudioRecorderChangeInfo &audioRecorderChangeInfo)
{
    MEDIA_LOGI("OnAudioCaptureChange() is called");
    MEDIA_LOGI("AVRecorderCallback OnAudioCaptureChange is start");
    SendAudioCaptureChangeCallback(audioRecorderChangeInfo);
}

void AVRecorderCallback::OnPhotoAssertAvailable(const std::string &uri)
{
    MEDIA_LOGI("OnPhotoAssertAvailable() is called");
    SendPhotoAssertAvailableCallback(uri);
}

ani_object AudioCaptureChangeInfoTaiheCallback::GetTaiheResult(ani_env *env)
{
    static const char *className = "L@ohos/multimedia/media/audio/AudioCapturerChangeInfo";
    ani_class cls {};
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className, &cls) == ANI_OK, nullptr,
        "Failed to find class: %{public}s", className);
    ani_method ctorMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", nullptr, &ctorMethod) == ANI_OK, nullptr,
        "Failed to find method: <ctor>");
    ani_object aniObject {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, ctorMethod, &aniObject) == ANI_OK, nullptr,
        "Call method <ctor> failed.");
    ani_method Setter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>streamId", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>streamId");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)value_.sessionId) == ANI_OK, nullptr, "<set>streamId fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>clientUid", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>clientUid");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)value_.clientUID) == ANI_OK, nullptr, "<set>clientUid fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>capturerState", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>capturerState");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)value_.capturerState) == ANI_OK, nullptr, "<set>capturerState fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>muted", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>muted");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_boolean)value_.muted) == ANI_OK, nullptr, "<set>muted fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>capturerInfo", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>capturerInfo");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        SetAudioCapturerInfo(env)) == ANI_OK, nullptr, "<set>capturerInfo fail");

    ani_object aniObjectDeviceInfo = SetDeviceInfo(env);

    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>deviceDescriptors", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>deviceDescriptors");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayDeviceDescriptors(env, aniObjectDeviceInfo)) == ANI_OK, nullptr, "<set>deviceDescriptors fail");
    return aniObject;
}

ani_object AudioCaptureChangeInfoTaiheCallback::AddArrayDeviceDescriptors(ani_env *env, ani_object &aniObject)
{
    ani_class cls {};
    static const std::string className = "Lescompat/Array;";
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className.c_str(), &cls), nullptr, "Can't find Lescompat/Array.");

    ani_method arrayConstructor {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", "I:V", &arrayConstructor), nullptr,
        "Can't find method <ctor> in Lescompat/Array.");
    ani_object aniObjectArray {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, arrayConstructor, &aniObjectArray, 1), nullptr,
        "Call method <ctor> failed.");

    ani_method setMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "$_set", "ILstd/core/Object;:V", &setMethod), nullptr,
        "Can't find method $_set in Lescompat/Array.");
    for (size_t i = 0; i < 1; i++) {
        CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObjectArray, setMethod, (ani_int)i, aniObject), nullptr,
            "Call method $_set failed.");
    }
    return aniObjectArray;
}

ani_object AudioCaptureChangeInfoTaiheCallback::SetAudioCapturerInfo(ani_env *env)
{
    static const char *className = "L@ohos/multimedia/media/audio/AudioCapturerInfo";
    ani_class cls {};
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className, &cls) == ANI_OK, nullptr,
        "Failed to find class: %{public}s", className);
    ani_method ctorMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", nullptr, &ctorMethod) == ANI_OK, nullptr,
        "Failed to find method: <ctor>");
    ani_object aniObject {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, ctorMethod, &aniObject) == ANI_OK, nullptr,
        "Call method <ctor> failed.");

    ani_method sourceSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>source", nullptr, &sourceSetter) == ANI_OK, nullptr,
        "Failed to find method: <set>source");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, sourceSetter,
        (ani_int)value_.capturerInfo.sourceType) == ANI_OK, nullptr, "<set>source fail");

    ani_method capturerFlagsSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>capturerFlags", nullptr, &capturerFlagsSetter) == ANI_OK,
        nullptr, "Failed to find method: <set>capturerFlags");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, capturerFlagsSetter,
        (ani_int)value_.capturerInfo.capturerFlags) == ANI_OK, nullptr, "<set>capturerFlags fail");
    return aniObject;
}

ani_object AudioCaptureChangeInfoTaiheCallback::SetDeviceInfo(ani_env *env)
{
    static const char *className = "L@ohos/multimedia/media/audio/AudioDeviceDescriptor";
    ani_class cls {};
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className, &cls) == ANI_OK, nullptr,
        "Failed to find class: %{public}s", className);
    ani_method ctorMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", nullptr, &ctorMethod) == ANI_OK, nullptr,
        "Failed to find method: <ctor>");
    ani_object aniObject {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, ctorMethod, &aniObject) == ANI_OK, nullptr,
        "Call method <ctor> failed.");
    SetDeviceProperty(env, aniObject);
    ani_method Setter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>sampleRates", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>sampleRates");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>(value_.inputDeviceInfo.audioStreamInfo.samplingRate.begin(),
        value_.inputDeviceInfo.audioStreamInfo.samplingRate.end()))) == ANI_OK, nullptr, "<set>sampleRates fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>channelCounts", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>channelCounts");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>(value_.inputDeviceInfo.audioStreamInfo.channels.begin(),
        value_.inputDeviceInfo.audioStreamInfo.channels.end()))) == ANI_OK, nullptr, "<set>channelCounts fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>channelMasks", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>channelMasks");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>({value_.inputDeviceInfo.channelMasks}))) == ANI_OK,
        nullptr, "<set>channelMasks fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>channelIndexMasks", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>channelIndexMasks");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>({value_.inputDeviceInfo.channelIndexMasks}))) == ANI_OK,
        nullptr, "<set>channelIndexMasks fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>encodingTypes", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>encodingTypes");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>({value_.inputDeviceInfo.audioStreamInfo.encoding}))) == ANI_OK,
        nullptr, "<set>encodingTypes fail");
    return aniObject;
}

ani_object AudioCaptureChangeInfoTaiheCallback::AddArrayInt(ani_env *env, const std::vector<int32_t> &vec)
{
    if (vec.size() == 0) {
        return nullptr;
    }
    ani_class cls {};
    static const std::string className = "Lescompat/Array;";
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className.c_str(), &cls), nullptr, "Can't find Lescompat/Array.");

    ani_method arrayConstructor {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", "I:V", &arrayConstructor), nullptr,
        "Can't find method <ctor> in Lescompat/Array.");
    ani_object aniObjectArray {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, arrayConstructor, &aniObjectArray, vec.size()), nullptr,
        "Call method <ctor> failed.");

    ani_method setMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "$_set", "ILstd/core/Object;:V", &setMethod), nullptr,
        "Can't find method $_set in Lescompat/Array.");

    for (size_t i = 0; i < vec.size(); i++) {
        ani_int aniInt = static_cast<ani_int>(vec[i]);
        CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObjectArray, setMethod, (ani_int)i, aniInt), nullptr,
            "Call method $_set failed.");
    }
    return aniObjectArray;
}

void AudioCaptureChangeInfoTaiheCallback::SetDeviceProperty(ani_env *env, ani_object &aniObject)
{
    static const char *className = "L@ohos/multimedia/media/audio/AudioDeviceDescriptor";
    ani_class cls {};
    CHECK_AND_RETURN_LOG(env->FindClass(className, &cls) == ANI_OK,
        "Failed to find class: %{public}s", className);
    ani_method ctorMethod {};
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<ctor>", nullptr, &ctorMethod) == ANI_OK,
        "Failed to find method: <ctor>");
    CHECK_AND_RETURN_LOG(env->Object_New(cls, ctorMethod, &aniObject) == ANI_OK,
        "Call method <ctor> failed.");
    ani_method Setter {};
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>deviceRole", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>deviceRole");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)value_.inputDeviceInfo.deviceRole) == ANI_OK, "<set>deviceRole fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>deviceType", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>deviceType");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)value_.inputDeviceInfo.deviceType) == ANI_OK, "<set>deviceType fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>id", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>id");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)value_.inputDeviceInfo.deviceId) == ANI_OK, "<set>id fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>name", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>name");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        ToAniString(env, value_.inputDeviceInfo.deviceName)) == ANI_OK, "<set>name fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>address", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>address");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        ToAniString(env, value_.inputDeviceInfo.macAddress)) == ANI_OK, "<set>address fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>networkId", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>networkId");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        ToAniString(env, value_.inputDeviceInfo.networkId)) == ANI_OK, "<set>networkId fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>displayName", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>displayName");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        ToAniString(env, value_.inputDeviceInfo.displayName)) == ANI_OK, "<set>displayName fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>interruptGroupId", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>interruptGroupId");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)value_.inputDeviceInfo.interruptGroupId) == ANI_OK, "<set>interruptGroupId fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>volumeGroupId", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>volumeGroupId");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)value_.inputDeviceInfo.volumeGroupId) == ANI_OK, "<set>volumeGroupId fail");
}

ani_string AudioCaptureChangeInfoTaiheCallback::ToAniString(ani_env *env, const std::string &str)
{
    ani_string aniString;
    CHECK_AND_RETURN_RET_LOG(env->String_NewUTF8(str.c_str(), str.size(), &aniString),
        aniString, "String_NewUTF8 failed");
    return aniString;
}
}
}