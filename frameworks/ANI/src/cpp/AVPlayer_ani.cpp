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
#include <array>
#include <iostream>
#include <memory>
#include "AVPlayer_ani.h"
#include "AVImageGenerator_enum.h"
#include "image_type.h"
#include "media_ani_log.h"

namespace OHOS {
namespace Media {

AVPlayerAni::AVPlayerAni() {};

AVPlayerAni::~AVPlayerAni() {};

void AVPlayerAni::SignError(int32_t code, const std::string &message, bool del)
{
    errMessage = message;
    errCode = code;
    errFlag = true;
    delFlag = del;
    ANI_ERR_LOG("SignError: %{public}s", message.c_str());
}

bool AVPlayerAni::IsLiveSource()
{
    return isLiveStream_;
}

bool AVPlayerAni::IsControllable()
{
    auto state = GetCurrentState();
    if (state == AVPlayerState::STATE_PREPARED || state == AVPlayerState::STATE_PLAYING ||
        state == AVPlayerState::STATE_PAUSED || state == AVPlayerState::STATE_COMPLETED) {
        return true;
    } else {
        return false;
    }
}

std::string AVPlayerAni::GetCurrentState()
{
    if (isReleased_.load()) {
        return AVPlayerState::STATE_RELEASED;
    }
    std::string curState = AVPlayerState::STATE_ERROR;
    static const std::map<PlayerStates, std::string> stateMap = {
        {PLAYER_IDLE, AVPlayerState::STATE_IDLE},
        {PLAYER_INITIALIZED, AVPlayerState::STATE_INITIALIZED},
        {PLAYER_PREPARED, AVPlayerState::STATE_PREPARED},
        {PLAYER_STARTED, AVPlayerState::STATE_PLAYING},
        {PLAYER_PAUSED, AVPlayerState::STATE_PAUSED},
        {PLAYER_STOPPED, AVPlayerState::STATE_STOPPED},
        {PLAYER_PLAYBACK_COMPLETE, AVPlayerState::STATE_COMPLETED},
        {PLAYER_STATE_ERROR, AVPlayerState::STATE_ERROR},
    };

    if (stateMap.find(state_) != stateMap.end()) {
        curState = stateMap.at(state_);
    }
    return curState;
}

ani_status AVPlayerAni::AVPlayerAniInit(ani_env *env)
{
    static const char *className = "L@ohos/multimedia/media/media/AVPlayerHandle;";
    ani_class cls;
    if (ANI_OK != env->FindClass(className, &cls)) {
        ANI_ERR_LOG("Failed to find class: %{public}s", className);
        return (ani_status)ANI_ERROR;
    }

    std::array methods = {
        ani_native_function {"setSpeed", nullptr, reinterpret_cast<void *>(AVPlayerAni::SetSpeed)},
        ani_native_function {"setVolume", nullptr, reinterpret_cast<void *>(AVPlayerAni::SetVolume)},
        ani_native_function {"seekmode", nullptr, reinterpret_cast<void *>(AVPlayerAni::Seekmode)},
        ani_native_function {"seekWithoutmode", nullptr, reinterpret_cast<void *>(AVPlayerAni::SeekWithoutmode)},
        ani_native_function {"prepareSync", nullptr, reinterpret_cast<void *>(AVPlayerAni::PrepareSync)},
        ani_native_function {"pauseSync", nullptr, reinterpret_cast<void *>(AVPlayerAni::PauseSync)},
        ani_native_function {"playSync", nullptr, reinterpret_cast<void *>(AVPlayerAni::PlaySync)},
        ani_native_function {"resetSync", nullptr, reinterpret_cast<void *>(AVPlayerAni::ResetSync)},
        ani_native_function {"stopSync", nullptr, reinterpret_cast<void *>(AVPlayerAni::StopSync)},
    };

    if (ANI_OK != env->Class_BindNativeMethods(cls, methods.data(), methods.size())) {
        ANI_ERR_LOG("Failed to bind native methods to: %{public}s", className);
        return (ani_status)ANI_ERROR;
    };
    return ANI_OK;
}

ani_object AVPlayerAni::Constructor([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_class clazz)
{
    std::unique_ptr<AVPlayerAni> nativeAVPlayerAni = std::make_unique<AVPlayerAni>();
    nativeAVPlayerAni->player_ = PlayerFactory::CreatePlayer();
    static const char *className = "L@ohos/multimedia/media/media/AVPlayerHandle;";
    ani_class cls;
    if (ANI_OK != env->FindClass(className, &cls)) {
        ANI_ERR_LOG("Failed to find class: %{public}s", className);
        ani_object nullobj = nullptr;
        return nullobj;
    }

    ani_method ctor;
    if (ANI_OK != env->Class_FindMethod(cls, "<ctor>", "J:V", &ctor)) {
        ANI_ERR_LOG("Failed to find method: %{public}s", "ctor");
        ani_object nullobj = nullptr;
        return nullobj;
    }

    ani_object AVPlayer_object;
    if (ANI_OK !=env->Object_New(cls, ctor, &AVPlayer_object,
        reinterpret_cast<ani_long>(nativeAVPlayerAni.release()))) {
        ANI_ERR_LOG("New Media Fail");
    }
    return AVPlayer_object;
}

AVPlayerAni* AVPlayerAni::Unwrapp(ani_env *env, ani_object object)
{
    ani_long helper;
    if (ANI_OK != env->Object_GetFieldByName_Long(object, "nativeAVPlayer", &helper)) {
        return nullptr;
    }
    return reinterpret_cast<AVPlayerAni*>(helper);
}

void AVPlayerAni::SetSpeed(ani_env *env, ani_object object, ani_enum_item speed)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }

    int32_t enumValue = SPEED_FORWARD_1_00_X;
    AVPlayerAni->IsLiveSource();
    if (AVPlayerAni->IsLiveSource()) {
        return;
    }
    if (enumValue < SPEED_FORWARD_0_75_X || enumValue > SPEED_FORWARD_0_125_X) {
        ANI_ERR_LOG("invalid parameters, please check the speed mode");
        return;
    }
    if (AVPlayerAni->IsControllable()) {
        ANI_ERR_LOG("current state is not prepared/playing/paused/completed, unsupport speed operation");
        return;
    }
    if (AVPlayerAni->player_!= nullptr) {
        AVPlayerAni->player_->SetPlaybackSpeed(static_cast<PlaybackRateMode>(enumValue));
    }
}

void AVPlayerAni::SetVolume(ani_env *env, ani_object object, ani_double volume)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }
    int32_t volumeValue = static_cast<int32_t>(volume);
    if (volumeValue < 0 || volumeValue > 1) {
        ANI_ERR_LOG("invalid parameters, check volume level");
        return;
    }

    if (AVPlayerAni->IsControllable()) {
        ANI_ERR_LOG("current state is not prepared/playing/paused/completed, unsupport volume operation");
        return;
    }
    if (AVPlayerAni->player_ != nullptr) {
        AVPlayerAni->player_->SetVolume(volumeValue, volumeValue);
    }
}

void AVPlayerAni::Seekmode(ani_env *env, ani_object object, ani_double timeMs, ani_enum_item mode)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni ->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }
    int32_t timeMsValue = static_cast<int32_t>(timeMs);
    int32_t modeValue;
    AVImageGeneratorEnumAni::EnumGetValueInt32(env, mode, modeValue);

    if (AVPlayerAni->IsLiveSource()) {
        ANI_ERR_LOG("The stream is live stream, not support seek");
        return;
    }

    if (timeMsValue < 0) {
        ANI_ERR_LOG("invalid parameters, please check seek time");
        return;
    }

    if (modeValue < SEEK_NEXT_SYNC || modeValue > SEEK_CONTINOUS) {
        ANI_ERR_LOG("invalid parameters, please check seek time");
        return;
    }

    if (AVPlayerAni->IsControllable()) {
        ANI_ERR_LOG("current state is not prepared/playing/paused/completed, unsupport seek operation");
        return;
    }
    if (AVPlayerAni->player_ != nullptr) {
        AVPlayerAni->player_->Seek(timeMsValue, TransferSeekMode(modeValue));
    }
}

void AVPlayerAni::SeekWithoutmode(ani_env *env, ani_object object, ani_double timeMs)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }
    int32_t timeMsValue = static_cast<int32_t>(timeMs);
    PlayerSeekMode modeVaule = PlayerSeekMode::SEEK_PREVIOUS_SYNC;
    if (AVPlayerAni->IsLiveSource()) {
        ANI_ERR_LOG("The stream is live stream, not support seek");
        return;
    }

    if (timeMsValue < 0) {
        ANI_ERR_LOG("invalid parameters, please check seek time");
        return;
    }

    if (AVPlayerAni->IsControllable()) {
        ANI_ERR_LOG("current state is not prepared/playing/paused/completed, unsupport seek operation");
        return;
    }
    if (AVPlayerAni->player_ != nullptr) {
        AVPlayerAni->player_->Seek(timeMsValue, modeVaule);
    }
}

PlayerSeekMode AVPlayerAni::TransferSeekMode(int32_t mode)
{
    PlayerSeekMode seekMode = PlayerSeekMode::SEEK_PREVIOUS_SYNC;
    switch (mode) {
        case 0:
            seekMode = PlayerSeekMode::SEEK_NEXT_SYNC;
            break;
        case 1:
            seekMode = PlayerSeekMode::SEEK_PREVIOUS_SYNC;
            break;
        case 2:
            seekMode = PlayerSeekMode::SEEK_CLOSEST;
            break;
        case 3:
            seekMode = PlayerSeekMode::SEEK_CONTINOUS;
            break;
        default:
            seekMode = PlayerSeekMode::SEEK_PREVIOUS_SYNC;
            break;
    }
    return seekMode;
}

void AVPlayerAni::ResetSync(ani_env *env, ani_object object)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }

    AVPlayerAni->isInterrupted_.store(false);
    if (AVPlayerAni->GetCurrentState() == AVPlayerState::STATE_RELEASED) {
        AVPlayerAni->SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT,
            "current state is released, unsupport reset operation");
        return;
    } else if (AVPlayerAni->GetCurrentState() == AVPlayerState::STATE_IDLE) {
        ANI_ERR_LOG("current state is idle, invalid operation");
    } else {
        int32_t ret = AVPlayerAni->player_->Reset();
        if (ret != MSERR_OK) {
            return;
        }
        AVPlayerAni->stopWait_ = false;
    }
    AVPlayerAni->isInterrupted_.store(true);
    AVPlayerAni->stateChangeCond_.notify_all();
}

void AVPlayerAni::PrepareSync(ani_env *env, ani_object object)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }

    auto state = AVPlayerAni->GetCurrentState();
    if (state != AVPlayerState::STATE_INITIALIZED &&
        state != AVPlayerState::STATE_STOPPED &&
        state != AVPlayerState::STATE_PREPARED) {
        AVPlayerAni->SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT,
            "current state is not stopped or initialized, unsupport prepare operation");
    } else {
        if (state == AVPlayerState::STATE_INITIALIZED ||
            state == AVPlayerState::STATE_STOPPED) {
            int32_t ret = AVPlayerAni->player_->PrepareAsync();
            if (ret != MSERR_OK) {
                return;
            }
            AVPlayerAni->stopWait_ = false;
            if (state == AVPlayerState::STATE_ERROR) {
                return;
            }
        } else if (state == AVPlayerState::STATE_PREPARED) {
            ANI_ERR_LOG("current state is prepared, invalid operation");
        } else {
            return;
        }
    }
    return;
}

void AVPlayerAni::PauseSync(ani_env *env, ani_object object)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }
    auto state = AVPlayerAni->GetCurrentState();
    if (state != AVPlayerState::STATE_PLAYING && state != AVPlayerState::STATE_PAUSED) {
        AVPlayerAni->SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT,
            "current state is not playing, unsupport pause operation");
    } else {
        if (state == AVPlayerState::STATE_PLAYING) {
            int32_t ret = AVPlayerAni->player_->Pause();
            if (ret != MSERR_OK) {
                return;
            }
            AVPlayerAni->stopWait_ = false;
        } else if (state == AVPlayerState::STATE_PAUSED) {
            ANI_ERR_LOG("current state is paused, invalid operation");
        } else {
            return;
        }
    }
    return;
}

void AVPlayerAni::PlaySync(ani_env *env, ani_object object)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }

    auto state = AVPlayerAni->GetCurrentState();
    if (state != AVPlayerState::STATE_PREPARED &&
        state != AVPlayerState::STATE_PAUSED &&
        state != AVPlayerState::STATE_COMPLETED &&
        state != AVPlayerState::STATE_PLAYING) {
        AVPlayerAni->SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT,
            "current state is not prepared/paused/completed, unsupport play operation");
    } else if (state == AVPlayerState::STATE_COMPLETED && AVPlayerAni->IsLiveSource()) {
        AVPlayerAni->SignError(MSERR_EXT_API9_UNSUPPORT_CAPABILITY,
            "In live mode, replay not be allowed.");
    } else {
        if (state == AVPlayerState::STATE_PREPARED ||
            state == AVPlayerState::STATE_PAUSED ||
            state == AVPlayerState::STATE_COMPLETED) {
            int32_t ret = AVPlayerAni->player_->Play();
            if (ret != MSERR_OK) {
                return;
            }
            AVPlayerAni->stopWait_ = false;
            if (state == AVPlayerState::STATE_ERROR) {
                return;
            }
        } else if (state == AVPlayerState::STATE_PLAYING) {
            ANI_ERR_LOG("current state is playing, invalid operation");
        } else {
            return;
        }
        return;
    }
}

void AVPlayerAni::StopSync(ani_env *env, ani_object object)
{
    auto AVPlayerAni = AVPlayerAni::Unwrapp(env, object);
    if (AVPlayerAni == nullptr || AVPlayerAni->player_ == nullptr) {
        ANI_ERR_LOG("AVPlayerAni is nullptr");
        return;
    }

    auto state = AVPlayerAni->GetCurrentState();
    if (state == AVPlayerState::STATE_IDLE ||
        state == AVPlayerState::STATE_INITIALIZED ||
        state == AVPlayerState::STATE_RELEASED ||
        state == AVPlayerState::STATE_ERROR) {
        AVPlayerAni->SignError(MSERR_EXT_API9_OPERATE_NOT_PERMIT,
            "current state is not prepared/playing/paused/completed, unsupport stop operation");
    } else {
        if (AVPlayerAni->IsControllable()) {
            int32_t ret = AVPlayerAni->player_->Stop();
            if (ret != MSERR_OK) {
                (void)MSErrorToExtErrorAPI9(static_cast<MediaServiceErrCode>(ret));
                return;
            }
            AVPlayerAni->stopWait_ = false;
        } else if (state == AVPlayerState::STATE_STOPPED) {
            ANI_ERR_LOG("current state is stopped, invalid operation");
        }  else {
            return;
        }
    }
    return;
}
}
}