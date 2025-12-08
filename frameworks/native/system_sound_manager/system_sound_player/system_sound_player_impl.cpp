/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "system_sound_player_impl.h"

#include "audio_system_manager.h"
#include "media_errors.h"
#include "system_sound_log.h"

// #include <fcntl.h>
// #include <sys/stat.h>
// #include <thread>

// #include "audio_info.h"
// #include "accesstoken_kit.h"
// #include "ipc_skeleton.h"
// #include "directory_ex.h"
// #include "ringtone_proxy_uri.h"
// #include "config_policy_utils.h"

// #include "audio_errors.h"
// #include "audio_routing_manager.h"
// #include "media_errors.h"
// #include "media_monitor_manager.h"
// #include "system_sound_log.h"
// #include "parameter.h"
// #include "system_sound_manager_impl.h"
// #include "system_sound_manager_utils.h"
// #include "system_sound_vibrator.h"


namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_AUDIO_NAPI, "SystemSoundPlayer"};
}

namespace OHOS {
namespace Media {
constexpr int32_t MAX_SOUND_POOL_STREAMS = 1; // ToDo: 待确认
constexpr int32_t LOAD_WAIT_SECONDS = 2; // ToDo: 待确认

SystemSoundPlayerImpl::SystemSoundPlayerImpl()
{
    MEDIA_LOGI("Construtor");
}

SystemSoundPlayerImpl::~SystemSoundPlayerImpl()
{
    MEDIA_LOGI("Destructor");
    if (!isReleased_) {
        (void)ReleaseInternal();
    }
}

bool SystemSoundPlayerImpl::IsSystemSoundTypeValid(SystemSoundType systemSoundType)
{
    bool result = false;
    switch (systemSoundType) {
        case PHOTO_SHUTTER:
        case VIDEO_RECORDING_BEGIN:
        case VIDEO_RECORDING_END:
            result = true;
            break;
        default:
            MEDIA_LOGW("The systemSoundType %{public}d is invalid!", systemSoundType);
            break;
    }
    return result;
}

bool SystemSoundPlayerImpl::InitSoundPoolPlayer()
{
    if (soundPool_ != nullptr) {
        MEDIA_LOGW("The sound pool player has been initialized!");
        return true;
    }

    AudioStandard::AudioRendererInfo audioRenderInfo;
    audioRenderInfo.contentType = AudioStandard::ContentType::CONTENT_TYPE_UNKNOWN;
    audioRenderInfo.streamUsage = AudioStandard::StreamUsage::STREAM_USAGE_MUSIC; // ToDo: 待确认
    audioRenderInfo.rendererFlags = AudioStandard::AUDIO_FLAG_NORMAL;
    soundPool_ = SoundPoolFactory::CreateSoundPool(MAX_SOUND_POOL_STREAMS, audioRenderInfo);
    if (soundPool_ == nullptr) {
        MEDIA_LOGE("Failed to create sound pool!");
        return false;
    }

    soundPoolCallback_ = std::make_shared<PlayerSoundPoolCallback>(shared_from_this());
    if (soundPoolCallback_ == nullptr) {
        MEDIA_LOGE("Failed to create PlayerSoundPoolCallback!");
        soundPool_ = nullptr;
        return false;
    }
    soundPool_->SetSoundPoolCallback(soundPoolCallback_);
    return true;
}

int32_t SystemSoundPlayerImpl::Load(SystemSoundType systemSoundType)
{
    if (!IsSystemSoundTypeValid(systemSoundType)) {
        MEDIA_LOGE("The systemSoundType %{public}d is invalid!", systemSoundType);
        return MSERR_INVALID_VAL;
    }

    MEDIA_LOGI("Load the systemSoundType: %{public}d", systemSoundType);
    std::lock_guard<std::mutex> lock(systemSoundPlayerMutex_);
    if (isReleased_) {
        MEDIA_LOGE("The SystemSoundPlayer has been released!");
        return MSERR_INVALID_OPERATION; // ToDo: 错误码待确认
    }

    if (soundIds_.count(systemSoundType) > 0 && soundIds_[systemSoundType] >= 0) {
        MEDIA_LOGI("The systemSoundType: %{public}d has been loaded.", systemSoundType);
        return MSERR_OK;
    }
    // Get the system sound path
    std::string filePath = AudioStandard::AudioSystemManager::GetInstance()->
        GetSystemSoundPath(static_cast<int32_t>(systemSoundType));
    if (filePath == "") {
        MEDIA_LOGE("Failed to get system sound path!");
        return MSERR_INVALID_VAL; // ToDo: 错误码待确认
    }

    // Load file with sound pool
    if (soundPool_ == nullptr && !InitSoundPoolPlayer()) {
        MEDIA_LOGE("Failed to init sound pool player!");
        return MSERR_INVALID_VAL; // ToDo: 错误码待确认
    }

    int32_t soundId = soundPool_->Load(filePath);
    if (soundId < 0) {
        MEDIA_LOGE("Prepare: Failed to load soundPool uri.");
        return MSERR_OPEN_FILE_FAILED; // ToDo: 错误码待确认
    }
    std::unique_lock<std::mutex> loadLock(loadMutex_);
    isLoadCompleted_ = false; // The flag needs to be reset because the Load function can be called repeatedly.
    loadCond_.wait_for(loadLock, std::chrono::seconds(LOAD_WAIT_SECONDS),
        [this]() { return isLoadCompleted_ || isReleased_; });
    CHECK_AND_RETURN_RET_LOG(!isReleased_, MSERR_INVALID_OPERATION, "The sound pool is released when it is preparing.");
    CHECK_AND_RETURN_RET_LOG(isLoadCompleted_, MSERR_OPEN_FILE_FAILED, "Failed to load audio uri: time out.");

    MEDIA_LOGI("Load the systemSoundType: %{public}d successfully. soundId: %{public}d", systemSoundType, soundId);
    soundIds_[systemSoundType] = soundId;
    return MSERR_OK;
}

int32_t SystemSoundPlayerImpl::Play(SystemSoundType systemSoundType)
{
    if (!IsSystemSoundTypeValid(systemSoundType)) {
        MEDIA_LOGE("The systemSoundType %{public}d is invalid!", systemSoundType);
        return MSERR_INVALID_VAL;
    }

    MEDIA_LOGI("Play the systemSoundType: %{public}d", systemSoundType);
    std::lock_guard<std::mutex> lock(systemSoundPlayerMutex_);
    if (isReleased_) {
        MEDIA_LOGE("The SystemSoundPlayer has been released!");
        return MSERR_INVALID_OPERATION; // ToDo: 错误码待确认
    }
    if (soundIds_.count(systemSoundType) == 0 || soundIds_[systemSoundType] < 0) {
        MEDIA_LOGE("The systemSoundType: %{public}d is not loaded!", systemSoundType);
        return MSERR_INVALID_OPERATION; // ToDo: 错误码待确认
    }
    PlayParams playParams {
        .loop = 0,
        .rate = 0, // default AudioRendererRate::RENDER_RATE_NORMAL
        .leftVolume = 1.0,
        .rightVolume = 1.0,
        .priority = 0,
        .parallelPlayFlag = false, // ???
    };
    int32_t streamId = soundPool_->Play(soundIds_[systemSoundType], playParams);
    if (streamId == 0) {
        MEDIA_LOGE("Failed to play the systemSoundType: %{public}d", systemSoundType);
        return MSERR_INVALID_OPERATION; // ToDo: 错误码待确认
    }
    return MSERR_OK;
}

int32_t SystemSoundPlayerImpl::Unload(SystemSoundType systemSoundType)
{
    if (!IsSystemSoundTypeValid(systemSoundType)) {
        MEDIA_LOGE("The systemSoundType %{public}d is invalid!", systemSoundType);
        return MSERR_INVALID_VAL;
    }

    MEDIA_LOGI("Unload the systemSoundType: %{public}d", systemSoundType);
    std::lock_guard<std::mutex> lock(systemSoundPlayerMutex_);
    if (isReleased_) {
        MEDIA_LOGE("The SystemSoundPlayer has been released!");
        return MSERR_INVALID_OPERATION; // ToDo: 错误码待确认
    }
    if (soundIds_.count(systemSoundType) == 0) {
        MEDIA_LOGW("The systemSoundType: %{public}d has been unloaded!", systemSoundType);
        return MSERR_OK;
    }
    if (soundIds_[systemSoundType] < 0) {
        soundIds_.erase(systemSoundType);
        return MSERR_OK; // ToDo: 错误码待确认
    }
    int32_t result = soundPool_->Unload(soundIds_[systemSoundType]);
    if (result != MSERR_OK) {
        MEDIA_LOGE("Failed to unload the systemSoundType: %{public}d", systemSoundType);
        return MSERR_INVALID_OPERATION; // ToDo: 错误码待确认
    }
    soundIds_.erase(systemSoundType);
    return MSERR_OK;
}

int32_t SystemSoundPlayerImpl::Release()
{
    MEDIA_LOGI("Release in");
    std::lock_guard<std::mutex> lock(systemSoundPlayerMutex_);
    if (isReleased_) {
        MEDIA_LOGW("The SystemSoundPlayer has been released!");
        return MSERR_OK;
    }
    return ReleaseInternal();
}

int32_t SystemSoundPlayerImpl::ReleaseInternal()
{
    MEDIA_LOGI("ReleaseInternal in");
    {
        std::lock_guard<std::mutex> loadLock(loadMutex_);
        isReleased_ = true;
        loadCond_.notify_all();
    }
    if (soundPool_ != nullptr) {
        (void)soundPool_->Release();
        soundPool_ = nullptr;
    }
    soundPoolCallback_ = nullptr;
    return MSERR_OK;
}

void SystemSoundPlayerImpl::OnLoadCompleted(int32_t soundId)
{
    MEDIA_LOGI("soundId: %{public}d", soundId);
    std::lock_guard<std::mutex> loadLock(loadMutex_);
    isLoadCompleted_ = true;
    loadCond_.notify_all();
}

void SystemSoundPlayerImpl::OnPlayFinished(int32_t streamID)
{
    MEDIA_LOGI("streamID: %{public}d", streamID);
}

void SystemSoundPlayerImpl::OnError(int32_t errorCode)
{
    MEDIA_LOGI("errorCode: %{public}d", errorCode);
}

// PlayerSoundPoolCallback class symbols
PlayerSoundPoolCallback::PlayerSoundPoolCallback(std::shared_ptr<SystemSoundPlayerImpl> systemSoundPlayerImpl)
    : systemSoundPlayerImpl_(systemSoundPlayerImpl) {}

void PlayerSoundPoolCallback::OnLoadCompleted(int32_t soundId)
{
    MEDIA_LOGI("OnLoadCompleted reported from sound pool. soundId: %{public}d", soundId);
    std::shared_ptr<SystemSoundPlayerImpl> systemSoundPlayerImpl = systemSoundPlayerImpl_.lock();
    if (systemSoundPlayerImpl == nullptr) {
        MEDIA_LOGE("The systemSoundPlayerImpl has been released.");
        return;
    }
    systemSoundPlayerImpl->OnLoadCompleted(soundId);
}

void PlayerSoundPoolCallback::OnPlayFinished(int32_t streamID)
{
    MEDIA_LOGI("OnPlayFinished reported from sound pool. streamID: %{public}d", streamID);
    std::shared_ptr<SystemSoundPlayerImpl> systemSoundPlayerImpl = systemSoundPlayerImpl_.lock();
    if (systemSoundPlayerImpl == nullptr) {
        MEDIA_LOGE("The systemSoundPlayerImpl has been released.");
        return;
    }
    systemSoundPlayerImpl->OnPlayFinished(streamID);
}

void PlayerSoundPoolCallback::OnError(int32_t errorCode)
{
    MEDIA_LOGE("OnError reported from sound pool. errorCode: %{public}d", errorCode);
    std::shared_ptr<SystemSoundPlayerImpl> systemSoundPlayerImpl = systemSoundPlayerImpl_.lock();
    if (systemSoundPlayerImpl == nullptr) {
        MEDIA_LOGE("The systemSoundPlayerImpl has been released.");
        return;
    }
    systemSoundPlayerImpl->OnError(errorCode);
}

// class SystemSoundPlayerFactory.
std::mutex SystemSoundPlayerFactory::g_systemSoundPlayerMutex;

std::shared_ptr<SystemSoundPlayer> SystemSoundPlayerFactory::CreateSystemSoundPlayer()
{
    MEDIA_LOGI("CreateSystemSoundPlayer in.");
    std::lock_guard<std::mutex> lock(g_systemSoundPlayerMutex);
    std::shared_ptr<SystemSoundPlayer> result = std::make_shared<SystemSoundPlayerImpl>();
    if (result == nullptr) {
        MEDIA_LOGE("Failed to CreateSystemSoundPlayer!");
    }
    return result;
}
} // namesapce AudioStandard
} // namespace OHOS
