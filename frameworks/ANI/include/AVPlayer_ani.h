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

 #ifndef FRAMEWORKS_ANI_INCLUDE_MEDIA_AVPLAYER_ANI_H
 #define FRAMEWORKS_ANI_INCLUDE_MEDIA_AVPLAYER_ANI_H

#include <ani.h>
#include "avmetadatahelper.h"
#include "player.h"
#include "media_ani_utils.h"
#include "task_queue.h"

namespace OHOS {
namespace Media {
namespace AVPlayerState {
    const std::string STATE_IDLE = "idle";
    const std::string STATE_INITIALIZED = "initialized";
    const std::string STATE_PREPARED = "prepared";
    const std::string STATE_PLAYING = "playing";
    const std::string STATE_PAUSED = "paused";
    const std::string STATE_STOPPED = "stopped";
    const std::string STATE_RELEASED = "released";
    const std::string STATE_ERROR = "error";
    const std::string STATE_COMPLETED = "completed";
}

namespace AVPlayerEvent {
    const std::string EVENT_STATE_CHANGE = "stateChange";
    const std::string EVENT_VOLUME_CHANGE = "volumeChange";
    const std::string EVENT_END_OF_STREAM = "endOfStream";
    const std::string EVENT_SEEK_DONE = "seekDone";
    const std::string EVENT_SPEED_DONE = "speedDone";
    const std::string EVENT_BITRATE_DONE = "bitrateDone";
    const std::string EVENT_TIME_UPDATE = "timeUpdate";
    const std::string EVENT_DURATION_UPDATE = "durationUpdate";
    const std::string EVENT_SUBTITLE_TEXT_UPDATE = "subtitleTextUpdate";
    const std::string EVENT_BUFFERING_UPDATE = "bufferingUpdate";
    const std::string EVENT_START_RENDER_FRAME = "startRenderFrame";
    const std::string EVENT_VIDEO_SIZE_CHANGE = "videoSizeChange";
    const std::string EVENT_AUDIO_INTERRUPT = "audioInterrupt";
    const std::string EVENT_AVAILABLE_BITRATES = "availableBitrates";
    const std::string EVENT_TRACKCHANGE = "trackChange";
    const std::string EVENT_TRACK_INFO_UPDATE = "trackInfoUpdate";
    const std::string EVENT_DRM_INFO_UPDATE = "mediaKeySystemInfoUpdate";
    const std::string EVENT_SET_DECRYPT_CONFIG_DONE = "setDecryptConfigDone";
    const std::string EVENT_AUDIO_DEVICE_CHANGE = "audioOutputDeviceChangeWithInfo";
    const std::string EVENT_SUBTITLE_UPDATE = "subtitleUpdate";
    const std::string EVENT_ERROR = "error";
    const std::string EVENT_AMPLITUDE_UPDATE = "amplitudeUpdate";
}

class AVPlayerAni {
public:
    AVPlayerAni();
    ~AVPlayerAni();
    static ani_status AVPlayerAniInit(ani_env *env);
    static ani_object Constructor([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_class clazz);
    static AVPlayerAni* Unwrapp(ani_env *env, ani_object object);

    static void SetSpeed(ani_env *env, ani_object object, ani_enum_item speed);
    static void SetVolume(ani_env *env, ani_object object, ani_double volume);
    static void ResetSync(ani_env *env, ani_object object);
    static void Seekmode(ani_env *env, ani_object object, ani_double timeMs, ani_enum_item mode);
    static void SeekWithoutmode(ani_env *env, ani_object object, ani_double timeMs);
    static void PrepareSync(ani_env *env, ani_object object);
    static void PauseSync(ani_env *env, ani_object object);
    static void PlaySync(ani_env *env, ani_object object);
    static void StopSync(ani_env *env, ani_object object);
    static PlayerSeekMode TransferSeekMode(int32_t mode);
    bool IsLiveSource();
    bool IsControllable();
    std::string GetCurrentState();
    void SignError(int32_t code, const std::string &message, bool del = true);
private:
    std::shared_ptr<Player> player_ = nullptr;
    std::atomic<bool> isReleased_ = false;
    PlayerStates state_ = PLAYER_IDLE;
    std::mutex mutex_;
    std::mutex taskMutex_;
    std::atomic<bool> isInterrupted_ = false;
    std::atomic<bool> stopWait_;
    std::condition_variable stateChangeCond_;
    bool errFlag = false;
    int32_t errCode = 0;
    std::string errMessage = "";
    bool delFlag = true;
    bool isLiveStream_ = false;
    std::shared_mutex drmMutex_{};
    std::multimap<std::string, std::vector<uint8_t>> localDrmInfos_;
    std::unique_ptr<TaskQueue> taskQue_;
};

} // namespace Media
} // namespace OHOS

#endif //FRAMEWORKS_ANI_INCLUDE_MEDIA_AVPLAYER_ANI_H