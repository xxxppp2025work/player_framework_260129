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

#ifndef SYSTEM_SOUND_MANAGER_PROXY_H
#define SYSTEM_SOUND_MANAGER_PROXY_H

#include <iostream>
#include <string>

namespace OHOS {
namespace Media {

const int32_t EXT_PROXY_UID = 1000;
const int32_t EXT_PROXY_SID = 66849;
const int32_t CMD_SET_EXT_RINGTONE_URI = 6;
const std::string EXT_SERVICE_AUDIO = "const.mulitimedia.service_audio";

enum ExtToneType : int32_t {
    EXT_TYPE_RINGTONE_ONE = 1,
    EXT_TYPE_NOTIFICATION = 2,
    EXT_TYPE_ALARMTONE = 4,
    EXT_TYPE_RINGTONE_TWO = 8,
    EXT_TYPE_MESSAGETONE_ONE = 16,
    EXT_TYPE_MESSAGETONE_TWO = 32,
};

class SystemSoundManagerProxy {
public:
    static SystemSoundManagerProxy& GetInstance();
    int32_t SetExtRingToneUri(const std::string &uri, const std::string &title, int32_t toneType);

private:
    SystemSoundManagerProxy();
    ~SystemSoundManagerProxy() {}
    void GetAudioDescriptor();
    std::string extServiceAudio_ = "";
};
} // namespace Media
} // namespace OHOS
#endif // SYSTEM_SOUND_MANAGER_PROXY_H
