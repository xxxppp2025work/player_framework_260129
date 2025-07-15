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

#include "system_tone_player_taihe.h"

#include <ani_signature_builder.h>
#include "access_token.h"
#include "accesstoken_kit.h"
#include "common_taihe.h"
#include "ipc_skeleton.h"
#include "media_core.h"
#include "ringtone_common_taihe.h"
#include "system_sound_log.h"
#include "tokenid_kit.h"

namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_AUDIO_NAPI, "SystemTonePlayerTaihe"};

const double DOUBLE_ZERO = 0.0;
const int32_t INVALID_PTR = 0;
const int32_t INVALID_STREAM_ID = -1;
const int32_t ALL_STREAMID = 0;
const std::string PLAY_FINISHED_CALLBACK_NAME = "playFinished";
const std::string ERROR_CALLBACK_NAME = "error";

constexpr char CLASS_NAME_TONEHAPTICSFEATURE[] =
    "L@ohos/multimedia/systemSoundManager/systemSoundManager/ToneHapticsFeature;";

static const std::map<OHOS::Media::ToneHapticsFeature, int32_t> ANI_TONEHAPTICSFEATURE_INDEX_MAP = {
    {OHOS::Media::ToneHapticsFeature::STANDARD, 0},
    {OHOS::Media::ToneHapticsFeature::GENTLE, 1},
};
}

using namespace ANI::Media;

namespace ANI::Media {

SystemTonePlayerImpl::SystemTonePlayerImpl(std::shared_ptr<OHOS::Media::SystemTonePlayer> systemTonePlayer)
{
    if (systemTonePlayer != nullptr) {
        systemTonePlayer_ = systemTonePlayer;
        if (systemTonePlayer_ != nullptr && callbackTaihe_ == nullptr) {
            callbackTaihe_ = std::make_shared<SystemTonePlayerCallbackTaihe>();
            if (callbackTaihe_ == nullptr) {
                CommonTaihe::ThrowError("No memory");
                return;
            }
            int32_t ret = systemTonePlayer_->SetSystemTonePlayerFinishedAndErrorCallback(callbackTaihe_);
            MEDIA_LOGI("SetSystemTonePlayerFinishedAndErrorCallback %{public}s", ret == 0 ? "succeess" : "failed");
        }
    }
}

SystemTonePlayerImpl::SystemTonePlayerImpl(int64_t ptr)
{
    SystemTonePlayerImpl* systemTonePlayerImpl = reinterpret_cast<SystemTonePlayerImpl*>(ptr);
    if (systemTonePlayerImpl == nullptr) {
        CommonTaihe::ThrowError("SystemTonePlayerImpl: systemTonePlayerImpl is nullptr!");
        return;
    }
    systemTonePlayer_ = systemTonePlayerImpl->systemTonePlayer_;
    callbackTaihe_ = systemTonePlayerImpl->callbackTaihe_;
}

SystemTonePlayer SystemTonePlayerImpl::GetSystemTonePlayerInstance(
    std::shared_ptr<OHOS::Media::SystemTonePlayer> &systemTonePlayer)
{
    return make_holder<SystemTonePlayerImpl, SystemTonePlayer>(systemTonePlayer);
}

::taihe::string SystemTonePlayerImpl::GetTitleSync()
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError(OHOS::Media::MSERR_INVALID_STATE, "GetTitleSync: The system tone player is nullptr!");
        return {};
    }

    return systemTonePlayer_->GetTitle();
}

void SystemTonePlayerImpl::SetAudioVolumeScale(double scale)
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError("SetAudioVolumeScale: systemTonePlayer_ is nullptr!");
        return;
    }

    int32_t ret = systemTonePlayer_->SetAudioVolume(scale);
    if (ret != OHOS::Media::MSERR_OK) {
        CommonTaihe::ThrowError(ret, "SetAudioVolumeScale: Operation is not supported or failed");
    }
}

double SystemTonePlayerImpl::GetAudioVolumeScale()
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError("GetAudioVolumeScale: systemTonePlayer_ is nullptr!");
        return DOUBLE_ZERO;
    }

    float volume;
    int32_t ret = systemTonePlayer_->GetAudioVolume(volume);
    if (ret != OHOS::Media::MSERR_OK) {
        CommonTaihe::ThrowError(ret, "GetAudioVolumeScale: Operation is not supported or failed");
        return DOUBLE_ZERO;
    }
    return static_cast<double>(volume);
}

static ani_status ToAniEnum(ani_env *env, OHOS::Media::ToneHapticsFeature value, ani_enum_item &aniEnumItem)
{
    CHECK_AND_RETURN_RET_LOG(env != nullptr, ANI_INVALID_ARGS, "Invalid env");

    auto it = ANI_TONEHAPTICSFEATURE_INDEX_MAP.find(value);
    CHECK_AND_RETURN_RET_LOG(it != ANI_TONEHAPTICSFEATURE_INDEX_MAP.end(), ANI_INVALID_ARGS,
        "Unsupport enum: %{public}d", value);
    ani_int enumIndex = static_cast<ani_int>(it->second);

    ani_enum aniEnum {};
    CHECK_AND_RETURN_RET_LOG(ANI_OK == env->FindEnum(CLASS_NAME_TONEHAPTICSFEATURE, &aniEnum),
        ANI_ERROR, "Find Enum Fail");
    CHECK_AND_RETURN_RET_LOG(ANI_OK == env->Enum_GetEnumItemByIndex(aniEnum, enumIndex, &aniEnumItem),
        ANI_ERROR, "Find Enum item Fail");
    return ANI_OK;
}

static ani_object ToAniToneHapticsFeature(OHOS::Media::ToneHapticsFeature feature)
{
    ani_enum_item aniEnumItem;
    if (ANI_OK != ToAniEnum(taihe::get_env(), feature, aniEnumItem)) {
        CommonTaihe::ThrowError("ToAniToneHapticsFeature: ToAniEnum failed");
        return nullptr;
    }
    return reinterpret_cast<ani_object>(aniEnumItem);
}

array<uintptr_t> SystemTonePlayerImpl::GetSupportedHapticsFeaturesSync()
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError("GetSupportedHapticsFeaturesSync: systemTonePlayer_ is nullptr!");
        return {};
    }

    std::vector<OHOS::Media::ToneHapticsFeature> toneHapticsFeatures;
    int32_t status = systemTonePlayer_->GetSupportHapticsFeatures(toneHapticsFeatures);
    if (status != OHOS::Media::MSERR_OK) {
        CommonTaihe::ThrowError(status, "GetSupportHapticsFeatures Error: Operation is not supported or failed");
        return {};
    }

    std::vector<uintptr_t> result;
    for (auto feature : toneHapticsFeatures) {
        result.emplace_back(reinterpret_cast<uintptr_t>(ToAniToneHapticsFeature(feature)));
    }
    return taihe::array<uintptr_t>(result);
}

void SystemTonePlayerImpl::SetHapticsFeature(uintptr_t hapticsFeature)
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError("SetHapticsFeature: systemTonePlayer_ is nullptr!");
        return;
    }
    int32_t value;
    if (ANI_OK != CommonTaihe::EnumGetValueInt32(
        taihe::get_env(), reinterpret_cast<ani_enum_item>(hapticsFeature), value)) {
        CommonTaihe::ThrowError("SetHapticsFeature: EnumGetValueInt32 failed");
        return;
    }
    int32_t status = systemTonePlayer_->SetHapticsFeature(static_cast<OHOS::Media::ToneHapticsFeature>(value));
    if (status != OHOS::Media::MSERR_OK) {
        CommonTaihe::ThrowError(status, "SetHapticsFeature Error: Operation is not supported or failed");
    }
}

uintptr_t SystemTonePlayerImpl::GetHapticsFeature()
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError("GetHapticsFeature: systemTonePlayer_ is nullptr!");
        return INVALID_PTR;
    }
    OHOS::Media::ToneHapticsFeature toneHapticsFeature;
    int32_t status = systemTonePlayer_->GetHapticsFeature(toneHapticsFeature);
    if (status != OHOS::Media::MSERR_OK) {
        CommonTaihe::ThrowError(status, "GetHapticsFeature Error: Operation is not supported or failed");
        return INVALID_PTR;
    }
    return reinterpret_cast<uintptr_t>(ToAniToneHapticsFeature(toneHapticsFeature));
}

void SystemTonePlayerImpl::PrepareSync()
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError(OHOS::Media::MSERR_INVALID_STATE, "PrepareSync: systemTonePlayer_ is nullptr!");
        return;
    }

    int32_t status = systemTonePlayer_->Prepare();
    if (status) {
        CommonTaihe::ThrowError(status, "PrepareSync: Operation is not supported or failed");
        return;
    }
}

int32_t SystemTonePlayerImpl::StartSync(optional_view<SystemToneOptions> toneOptions)
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError(OHOS::Media::MSERR_INVALID_STATE, "StartSync: systemTonePlayer_ is nullptr!");
        return INVALID_STREAM_ID;
    }

    OHOS::Media::SystemToneOptions systemToneOptions {false, false};
    if (toneOptions.has_value()) {
        systemToneOptions.muteAudio = toneOptions->muteAudio.value_or(false);
        systemToneOptions.muteHaptics = toneOptions->muteHaptics.value_or(false);
    }

    int32_t streamID = systemTonePlayer_->Start(systemToneOptions);
    std::shared_ptr<SystemTonePlayerCallbackTaihe> cb =
        std::static_pointer_cast<SystemTonePlayerCallbackTaihe>(callbackTaihe_);
    if (cb) {
        cb->RemovePlayFinishedCallbackReference(streamID);
    }
    return streamID;
}

void SystemTonePlayerImpl::StopSync(int32_t id)
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError(OHOS::Media::MSERR_INVALID_STATE, "StopSync: systemTonePlayer_ is nullptr!");
        return;
    }

    int32_t status = systemTonePlayer_->Stop(id);
    if (status) {
        CommonTaihe::ThrowError(status, "StopSync: Operation is not supported or failed");
        return;
    }
}

void SystemTonePlayerImpl::ReleaseSync()
{
    if (systemTonePlayer_ == nullptr) {
        CommonTaihe::ThrowError(OHOS::Media::MSERR_INVALID_STATE, "ReleaseSync: systemTonePlayer_ is nullptr!");
        return;
    }

    int32_t status = systemTonePlayer_->Release();
    if (status) {
        CommonTaihe::ThrowError(status, "ReleaseSync: Operation is not supported or failed");
        return;
    }
}

void SystemTonePlayerImpl::OnPlayFinished(int32_t streamId, callback_view<void(int32_t)> callback)
{
    if (systemTonePlayer_ == nullptr || callbackTaihe_ == nullptr) {
        MEDIA_LOGE("OnPlayFinished: systemTonePlayer_ or callbackTaihe_ is nullptr!");
        CommonTaihe::ThrowError(TAIHE_ERR_INPUT_INVALID, TAIHE_ERR_INPUT_INVALID_INFO);
        return;
    }

    if (!(systemTonePlayer_->IsStreamIdExist(streamId) || streamId == ALL_STREAMID)) {
        MEDIA_LOGE("streamId is not exists");
        CommonTaihe::ThrowError(TAIHE_ERR_PARAM_CHECK_ERROR, TAIHE_ERR_PARAM_CHECK_ERROR_INFO);
        return;
    }

    std::shared_ptr<taihe::callback<void(int32_t)>> taiheCallback =
        std::make_shared<taihe::callback<void(int32_t)>>(callback);
    std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);
    std::shared_ptr<AutoRef> autoRef = std::make_shared<AutoRef>(taihe::get_env(), cacheCallback);
    callbackTaihe_->SavePlayFinishedCallbackReference(PLAY_FINISHED_CALLBACK_NAME, autoRef, streamId);
}

void SystemTonePlayerImpl::OffPlayFinished(optional_view<callback<void(int32_t)>> callback)
{
    if (systemTonePlayer_ == nullptr || callbackTaihe_ == nullptr) {
        MEDIA_LOGE("OffPlayFinished: systemTonePlayer_ or callbackTaihe_ is nullptr!");
        CommonTaihe::ThrowError(TAIHE_ERR_INPUT_INVALID, TAIHE_ERR_INPUT_INVALID_INFO);
        return;
    }

    std::shared_ptr<AutoRef> autoRef = nullptr;
    if (callback.has_value()) {
        std::shared_ptr<taihe::callback<void(int32_t)>> taiheCallback =
            std::make_shared<taihe::callback<void(int32_t)>>(callback.value());
        std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);
        autoRef = std::make_shared<AutoRef>(taihe::get_env(), cacheCallback);
    }
    callbackTaihe_->RemoveCallbackReference(PLAY_FINISHED_CALLBACK_NAME, autoRef);
}

void SystemTonePlayerImpl::OnError(callback_view<void(uintptr_t)> callback)
{
    if (systemTonePlayer_ == nullptr || callbackTaihe_ == nullptr) {
        MEDIA_LOGE("OnError: systemTonePlayer_ or callbackTaihe_ is nullptr!");
        CommonTaihe::ThrowError(TAIHE_ERR_INPUT_INVALID, TAIHE_ERR_INPUT_INVALID_INFO);
        return;
    }

    std::shared_ptr<taihe::callback<void(uintptr_t)>> taiheCallback =
        std::make_shared<taihe::callback<void(uintptr_t)>>(callback);
    std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);
    std::shared_ptr<AutoRef> autoRef = std::make_shared<AutoRef>(taihe::get_env(), cacheCallback);
    callbackTaihe_->SaveCallbackReference(ERROR_CALLBACK_NAME, autoRef);
}

void SystemTonePlayerImpl::OffError(optional_view<callback<void(uintptr_t)>> callback)
{
    if (systemTonePlayer_ == nullptr || callbackTaihe_ == nullptr) {
        MEDIA_LOGE("OffError: systemTonePlayer_ or callbackTaihe_ is nullptr!");
        CommonTaihe::ThrowError(TAIHE_ERR_INPUT_INVALID, TAIHE_ERR_INPUT_INVALID_INFO);
        return;
    }

    std::shared_ptr<AutoRef> autoRef = nullptr;
    if (callback.has_value()) {
        std::shared_ptr<taihe::callback<void(uintptr_t)>> taiheCallback =
            std::make_shared<taihe::callback<void(uintptr_t)>>(callback.value());
        std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);
        autoRef = std::make_shared<AutoRef>(taihe::get_env(), cacheCallback);
    }
    callbackTaihe_->RemoveCallbackReference(ERROR_CALLBACK_NAME, autoRef);
}

ani_object SystemTonePlayerImpl::CreateEtsSystemTonePlayer(ani_env* env,
    std::shared_ptr<OHOS::Media::SystemTonePlayer> systemTonePlayer)
{
    if (env == nullptr || systemTonePlayer == nullptr) {
        CommonTaihe::ThrowError("CreateEtsSystemTonePlayer: env or systemTonePlayer is nullptr!");
        return nullptr;
    }
    std::unique_ptr<SystemTonePlayerImpl> systemTonePlayerImpl = std::make_unique<SystemTonePlayerImpl>();
    systemTonePlayerImpl->systemTonePlayer_ = systemTonePlayer;
    if (systemTonePlayerImpl->systemTonePlayer_ != nullptr && systemTonePlayerImpl->callbackTaihe_ == nullptr) {
        systemTonePlayerImpl->callbackTaihe_ = std::make_shared<SystemTonePlayerCallbackTaihe>();
        CHECK_AND_RETURN_RET_LOG(systemTonePlayerImpl->callbackTaihe_ != nullptr, nullptr, "No memory");
        int32_t ret = systemTonePlayerImpl->systemTonePlayer_->SetSystemTonePlayerFinishedAndErrorCallback(
            systemTonePlayerImpl->callbackTaihe_);
        MEDIA_LOGI("SetSystemTonePlayerFinishedAndErrorCallback %{public}s", ret == 0 ? "succeess" : "failed");
    }

    arkts::ani_signature::Module moduleSignature =
        arkts::ani_signature::Builder::BuildModule("multimedia.systemTonePlayer");
    ani_module moduleName;
    if (env->FindModule(moduleSignature.Descriptor().c_str(), &moduleName) != ANI_OK) {
        MEDIA_LOGE("CreateEtsSystemTonePlayer: FindModule failed");
        return nullptr;
    }
    ani_function createFunc;
    if (env->Module_FindFunction(moduleName, "createSystemTonePlayerByPtr", nullptr, &createFunc) != ANI_OK) {
        MEDIA_LOGE("CreateEtsSystemTonePlayer: Module_FindFunction failed");
        return nullptr;
    }
    ani_ref systemTonePlayerObj;
    if (ANI_OK != env->Function_Call_Ref(createFunc, &systemTonePlayerObj,
        reinterpret_cast<ani_long>(systemTonePlayerImpl.get()))) {
        MEDIA_LOGE("CreateEtsSystemTonePlayer: CreateSystemTonePlayerByPtr failed");
        return nullptr;
    }
    systemTonePlayerImpl.release();
    return reinterpret_cast<ani_object>(systemTonePlayerObj);
}

SystemTonePlayer CreateSystemTonePlayerByPtr(int64_t ptr)
{
    return make_holder<SystemTonePlayerImpl, SystemTonePlayer>(ptr);
}
} // namespace ANI::Media

TH_EXPORT_CPP_API_CreateSystemTonePlayerByPtr(ANI::Media::CreateSystemTonePlayerByPtr);