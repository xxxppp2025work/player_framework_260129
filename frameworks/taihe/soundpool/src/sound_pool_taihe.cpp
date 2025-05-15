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

#include "sound_pool_taihe.h"
#include "media_log.h"
#include "media_errors.h"
#include "media_dfx.h"
#include "sound_pool_callback_taihe.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_SOUNDPOOL, "SoundPoolTaihe"};
}

namespace ANI {
namespace Media {
int32_t SoundPoolImpl::maxStreams = 0;
OHOS::AudioStandard::AudioRendererInfo SoundPoolImpl::rendererInfo;

SoundPoolImpl::SoundPoolImpl(int32_t maxStreams, uintptr_t audioRendererInfo)
{
    ani_env *env = taihe::get_env();
    SoundPoolImpl::ParseAudioRendererInfo(env, reinterpret_cast<ani_object>(audioRendererInfo),
        SoundPoolImpl::rendererInfo);
    soundPool_ = OHOS::Media::SoundPoolFactory::CreateSoundPool(maxStreams, SoundPoolImpl::rendererInfo);
    callbackTaihe_ =  std::make_shared<SoundPoolCallBackTaihe>();
    soundPool_->SetSoundPoolCallback(callbackTaihe_);
}

void SoundPoolImpl::ParseAudioRendererInfo(ani_env *env, ani_object src,
    OHOS::AudioStandard::AudioRendererInfo &audioRendererInfo)
{
    static const char *className = "L@ohos/multimedia/media/audio/AudioRendererInfo";
    ani_class cls {};
    CHECK_AND_RETURN_LOG(env->FindClass(className, &cls), "Failed to find class: %{public}s", className);
    ani_method contentGetter {};
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<get>content", nullptr, &contentGetter),
        "Failed to find method: <get>content");
    ani_int content {};
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Int(src, contentGetter, &content), "<get>content fail");
    audioRendererInfo.contentType = static_cast<OHOS::AudioStandard::ContentType>(content);

    ani_method usageGetter {};
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<get>usage", nullptr, &usageGetter),
        "Failed to find method: <get>usage");
    ani_int usage {};
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Int(src, usageGetter, &usage), "<get>usage fail");
    audioRendererInfo.streamUsage = static_cast<OHOS::AudioStandard::StreamUsage>(usage);

    ani_method rendererFlagsGetter {};
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<get>rendererFlags", nullptr, &rendererFlagsGetter),
        "Failed to find method: <get>rendererFlags");
    ani_int rendererFlags {};
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Int(src, rendererFlagsGetter, &rendererFlags),
        "<get>rendererFlags fail");
    audioRendererInfo.rendererFlags = static_cast<int32_t>(rendererFlags);
}

RetInfo GetRetInfo(int32_t errCode, const std::string &operate, const std::string &param, const std::string &add = "")
{
    MEDIA_LOGE("failed to %{public}s, param %{public}s, errCode = %{public}d", operate.c_str(), param.c_str(), errCode);
    MediaServiceExtErrCodeAPI9 err = MSErrorToExtErrorAPI9(static_cast<MediaServiceErrCode>(errCode));
    if (errCode == MSERR_UNSUPPORT_VID_PARAMS) {
        return RetInfo(err, "The video parameter is not supported. Please check the type and range.");
    }

    if (errCode == MSERR_UNSUPPORT_AUD_PARAMS) {
        return RetInfo(err, "The audio parameter is not supported. Please check the type and range.");
    }

    std::string message;
    if (err == MSERR_EXT_API9_INVALID_PARAMETER) {
        message = MSExtErrorAPI9ToString(err, param, "") + add;
    } else {
        message = MSExtErrorAPI9ToString(err, operate, "") + add;
    }

    MEDIA_LOGE("errCode: %{public}d, errMsg: %{public}s", err, message.c_str());
    return RetInfo(err, message);
}

SoundPool CreateSoundPoolSync(int32_t maxStreams, uintptr_t audioRendererInfo)
{
    return make_holder<SoundPoolImpl, SoundPool>(maxStreams, audioRendererInfo);
}

int32_t SoundPoolImpl::PlaySync(int32_t soundID, optional_view<PlayParameters> params)
{
    MediaTrace trace("SoundPool::TaihePlay");
    MEDIA_LOGI("SoundPoolTaihe::TaihePlay");

    soundId_ = soundID;
    if (params.has_value()) {
        int32_t ret = ParserPlayOption(params.value());
        MEDIA_LOGE("failed to SendEvent, ret = %{public}d", ret);
    }

    if (soundPool_ == nullptr) {
        MEDIA_LOGE("soundPool_ is nullptr!");
    }
    int32_t streamId = soundPool_->Play(soundId_, playParameters_);
    if (streamId < 0) {
        SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT, "play sound failed");
    }
    MEDIA_LOGI("The taihe thread of play finishes execution and returns, streamId: %{public}d", streamId);
    return streamId;
}

int32_t SoundPoolImpl::ParserPlayOption(const PlayParameters &params)
{
    CHECK_AND_RETURN_RET(soundId_ > 0,
        (SoundPoolAsyncSignError(MSERR_INVALID_VAL, "getplaysoundId", "soundId"), MSERR_INVALID_VAL));
    if (params.loop.has_value()) {
        playParameters_.loop = static_cast<int32_t>(params.loop.value());
    }
    if (params.rate.has_value()) {
        playParameters_.rate = static_cast<int32_t>(params.rate.value());
    }
    if (params.leftVolume.has_value()) {
        playParameters_.leftVolume = static_cast<float>(params.leftVolume.value());
    }
    if (params.rightVolume.has_value()) {
        playParameters_.rightVolume = static_cast<float>(params.rightVolume.value());
    }
    if (params.priority.has_value()) {
        playParameters_.priority = static_cast<int32_t>(params.priority.value());
    }
    if (params.parallelPlayFlag.has_value()) {
        playParameters_.parallelPlayFlag = static_cast<bool>(params.parallelPlayFlag.value());
    }
    MEDIA_LOGI("playParameters_ loop:%{public}d, rate:%{public}d, leftVolume:%{public}f, rightvolume:%{public}f,"
        "priority:%{public}d, parallelPlayFlag:%{public}d", playParameters_.loop, playParameters_.rate,
        playParameters_.leftVolume, playParameters_.rightVolume, playParameters_.priority,
        playParameters_.parallelPlayFlag);
    return MSERR_OK;
}

int32_t SoundPoolImpl::LoadSync(string_view uri)
{
    MediaTrace trace("SoundPool::JsLoad");
    MEDIA_LOGI("SoundPoolNapi::JsLoad");
    int32_t soundId;
    std::string url = static_cast<std::string>(uri);
    soundId = soundPool_->Load(url);
    if (soundId < 0) {
        SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT, "load sound failed");
    }
    return soundId;
}

int32_t SoundPoolImpl::LoadWithFdSync(int32_t fd, double offset, double length)
{
    MediaTrace trace("SoundPool::JsLoad");
    MEDIA_LOGI("SoundPoolNapi::JsLoad");
    int32_t soundId =
        soundPool_->Load(fd, static_cast<int64_t>(offset), static_cast<int64_t>(length));
    if (soundId < 0) {
        SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT, "load sound failed");
    }
    return soundId;
}

void SoundPoolImpl::StopSync(int32_t streamID)
{
    MediaTrace trace("SoundPool::JsStop");
    MEDIA_LOGI("SoundPoolNapi::JsStop");
    int32_t streamID_ = streamID;
    CHECK_AND_RETURN_LOG(soundPool_ != nullptr, "soundPool_ is nullptr!");
    int32_t ret = soundPool_->Stop(streamID_);
    if (ret != MSERR_OK) {
        SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT, "stop streamId failed");
    }
    MEDIA_LOGI("The taihe thread of stop finishes execution and returns");
}

void SoundPoolImpl::UnloadSync(int32_t soundID)
{
    MediaTrace trace("SoundPool::JsUnload");
    MEDIA_LOGI("SoundPoolNapi::JsUnload");
    int32_t soundID_ = soundID;
    CHECK_AND_RETURN_LOG(soundPool_ != nullptr, "soundPool_ is nullptr!");
    int32_t ret = soundPool_->Unload(soundID_);
    if (ret != MSERR_OK) {
        SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT, "unLoad soundID failed");
    }
    MEDIA_LOGI("The js thread of Unload finishes execution and returns, soundID: %{public}d",
        soundID_);
}

void SoundPoolImpl::ReleaseSync()
{
    MediaTrace trace("SoundPool::JsRelease");
    MEDIA_LOGI("SoundPoolNapi::JsRelease");
    CHECK_AND_RETURN_LOG(soundPool_ != nullptr, "soundPool_ is nullptr!");
    int32_t ret = soundPool_->Release();
    CHECK_AND_RETURN_LOG(ret == MSERR_OK, "Release failed!");
    CHECK_AND_RETURN_LOG(callbackTaihe_ != nullptr, "release callbackTaihe_ is nullptr!");
    CancelCallback(callbackTaihe_);
}

void SoundPoolImpl::OnError(callback_view<void(uintptr_t)> callback)
{
    MediaTrace trace("AVTranscoderImpl::OnError");
    MEDIA_LOGI("OnError Start");

    std::string callbackName = SoundPoolEvent::EVENT_ERROR;
    ani_env *env = get_env();
    std::shared_ptr<taihe::callback<void(uintptr_t)>> taiheCallback =
            std::make_shared<taihe::callback<void(uintptr_t)>>(callback);
    std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);

    std::shared_ptr<AutoRef> autoRef = std::make_shared<AutoRef>(env, cacheCallback);
    SetCallbackReference(callbackName, autoRef);
    MEDIA_LOGI("OnError End");
}

void SoundPoolImpl::OffError(optional_view<callback<void(uintptr_t)>> callback)
{
    MediaTrace trace("SoundPoolImpl::OffError");
    MEDIA_LOGI("OffError Start");

    std::string callbackName = SoundPoolEvent::EVENT_ERROR;

    CancelCallbackReference(callbackName);
    MEDIA_LOGI("OffError End");
}

void SoundPoolImpl::OnPlayFinishedWithStreamId(callback_view<void(int32_t)> callback)
{
    MediaTrace trace("SoundPoolImpl::OnPlayFinishedWithStreamId");
    MEDIA_LOGI("OnPlayFinishedWithStreamId Start");
    std::string callbackName = SoundPoolEvent::EVENT_PLAY_FINISHED_WITH_STREAM_ID;
    ani_env *env = get_env();
    std::shared_ptr<taihe::callback<void(int32_t)>> taiheCallback =
            std::make_shared<taihe::callback<void(int32_t)>>(callback);
    std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);

    std::shared_ptr<AutoRef> autoRef = std::make_shared<AutoRef>(env, cacheCallback);
    SetCallbackReference(callbackName, autoRef);
}

void SoundPoolImpl::OffPlayFinishedWithStreamId(optional_view<callback<void(int32_t)>> callback)
{
    MediaTrace trace("SoundPoolImpl::OffPlayFinishedWithStreamId");
    MEDIA_LOGI("OffPlayFinishedWithStreamId Start");

    std::string callbackName = SoundPoolEvent::EVENT_PLAY_FINISHED_WITH_STREAM_ID;

    CancelCallbackReference(callbackName);
    MEDIA_LOGI("OffPlayFinishedWithStreamId End");
}

void SoundPoolImpl::OnLoadComplete(callback_view<void(int32_t)> callback)
{
    MediaTrace trace("SoundPoolImpl::OnLoadComplete");
    MEDIA_LOGI("OnLoadComplete Start");
    std::string callbackName = SoundPoolEvent::EVENT_LOAD_COMPLETED;
    ani_env *env = get_env();
    std::shared_ptr<taihe::callback<void(int32_t)>> taiheCallback =
            std::make_shared<taihe::callback<void(int32_t)>>(callback);
    std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);

    std::shared_ptr<AutoRef> autoRef = std::make_shared<AutoRef>(env, cacheCallback);
    SetCallbackReference(callbackName, autoRef);
}

void SoundPoolImpl::OffLoadComplete(optional_view<callback<void(int32_t)>> callback)
{
    MediaTrace trace("SoundPoolImpl::OffLoadComplete");
    MEDIA_LOGI("OffLoadComplete Start");

    std::string callbackName = SoundPoolEvent::EVENT_LOAD_COMPLETED;

    CancelCallbackReference(callbackName);
    MEDIA_LOGI("OffLoadComplete End");
}

void SoundPoolImpl::OnPlayFinished(callback_view<void(uintptr_t)> callback)
{
    MediaTrace trace("SoundPoolImpl::OnPlayFinished");
    MEDIA_LOGI("OnPlayFinished Start");

    std::string callbackName = SoundPoolEvent::EVENT_PLAY_FINISHED;
    ani_env *env = get_env();
    std::shared_ptr<taihe::callback<void(uintptr_t)>> taiheCallback =
            std::make_shared<taihe::callback<void(uintptr_t)>>(callback);
    std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);

    std::shared_ptr<AutoRef> autoRef = std::make_shared<AutoRef>(env, cacheCallback);
    SetCallbackReference(callbackName, autoRef);
    MEDIA_LOGI("OnPlayFinished End");
}

void SoundPoolImpl::OffPlayFinished(optional_view<callback<void(uintptr_t)>> callback)
{
    MediaTrace trace("SoundPoolImpl::OffPlayFinished");
    MEDIA_LOGI("OffPlayFinished Start");

    std::string callbackName = SoundPoolEvent::EVENT_PLAY_FINISHED;

    CancelCallbackReference(callbackName);
    MEDIA_LOGI("OffPlayFinished End");
}

void SoundPoolImpl::SetCallbackReference(const std::string &callbackName, std::shared_ptr<AutoRef> ref)
{
    eventCbMap_[callbackName] = ref;
    CHECK_AND_RETURN_LOG(callbackTaihe_ != nullptr, "soundpoolCb_ is nullptr!");
    auto taiheCb = std::static_pointer_cast<SoundPoolCallBackTaihe>(callbackTaihe_);
    taiheCb->SaveCallbackReference(callbackName, ref);
}

void SoundPoolImpl::CancelCallbackReference(const std::string &callbackName)
{
    CHECK_AND_RETURN_LOG(callbackTaihe_ != nullptr, "soundpoolCb_ is nullptr!");
    auto taiheCb = std::static_pointer_cast<SoundPoolCallBackTaihe>(callbackTaihe_);
    taiheCb->CancelCallbackReference(callbackName);
    eventCbMap_[callbackName] = nullptr;
}

void SoundPoolImpl::CancelCallback(std::shared_ptr<ISoundPoolCallback> callback)
{
    CHECK_AND_RETURN_LOG(callback != nullptr, "soundpoolCb_ is nullptr!");
    auto taiheCb = std::static_pointer_cast<SoundPoolCallBackTaihe>(callback);
    taiheCb->ClearCallbackReference();
}

void SoundPoolImpl::SignError(int32_t code, const std::string &message, bool del)
{
    errMessage = message;
    errCode = code;
    errFlag = true;
    delFlag = del;
    MEDIA_LOGE("SignError: %{public}s", message.c_str());
    set_business_error(errCode, errMessage);
}

void SoundPoolImpl::SoundPoolAsyncSignError(int32_t errCode, const std::string &operate,
    const std::string &param, const std::string &add)
{
    RetInfo retInfo = GetRetInfo(errCode, operate, param, add);
    SignError(retInfo.first, retInfo.second);
}

}
}

TH_EXPORT_CPP_API_CreateSoundPoolSync(ANI::Media::CreateSoundPoolSync);