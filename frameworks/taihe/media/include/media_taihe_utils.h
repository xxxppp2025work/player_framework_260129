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
#ifndef MEDIA_TAIHE_UTILS_H
#define MEDIA_TAIHE_UTILS_H

#include "ohos.multimedia.media.proj.hpp"
#include "ohos.multimedia.media.impl.hpp"
#include "audio_info.h"
#include "taihe/runtime.hpp"
#include "audio_effect.h"
#include "audio_device_descriptor.h"

namespace ANI {
namespace Media {
using namespace taihe;
using namespace ohos::multimedia::media;

constexpr char CLASS_NAME_BUSINESSERROR[] = "L@ohos/base/BusinessError;";

struct MediaKeySystemInfo {
    std::string uuid; 
    std::vector<uint8_t> pssh;
};
class MediaTaiheUtils {
public:
    static string ToTaiheString(const std::string &src);
    template <typename EnumType>
    static bool GetEnumKeyByValue(int32_t value, typename EnumType::key_t &key);
    static ani_object ToBusinessError(ani_env *env, int32_t code, const std::string &message);
    static ani_object CreateAudioRendererInfo(ani_env *env,
        OHOS::AudioStandard::AudioRendererInfo &audioRendererInfo);
    static void ParseAudioRendererInfo(ani_env *env, ani_object src,
        OHOS::AudioStandard::AudioRendererInfo &audioRendererInfo);
    static void ToAniEnum(ani_env *env, OHOS::AudioStandard::InterruptMode value, ani_enum_item &aniEnumItem);
    static ani_object CreateInterruptEvent(ani_env *env, OHOS::AudioStandard::InterruptEvent &InterruptEvent);
    static ani_object CreateMediaKeySystemInfo(ani_env *env, ANI::Media::MediaKeySystemInfo &mediaKeySystemInfo);
    static ani_string ToAniString(ani_env *env, const std::string &str);
    static void SetDeviceProperty(ani_env *env, ani_object &aniObject,
        OHOS::AudioStandard::AudioDeviceDescriptor& audioDeviceDescriptor);
    static ani_object SetDeviceInfo(ani_env *env, OHOS::AudioStandard::AudioDeviceDescriptor& audioDeviceDescriptor);
    static ani_object AddArrayInt(ani_env *env, const std::vector<int32_t> &vec);
    static uintptr_t GetUndefined(ani_env* env);
};
}
}
#endif // MEDIA_TAIHE_UTILS_H