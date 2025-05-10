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

#include "media_taihe_utils.h"
#include "media_log.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_RECORDER, "MediaTaiheUtils"};
}

namespace ANI {
namespace Media {

static const std::map<OHOS::AudioStandard::InterruptMode, int32_t> TAIHE_INTERRUPTMODE_INDEX_MAP = {
    {OHOS::AudioStandard::InterruptMode::SHARE_MODE, 0},
    {OHOS::AudioStandard::InterruptMode::INDEPENDENT_MODE, 1},
};

string MediaTaiheUtils::ToTaiheString(const std::string &src)
{
    return ::taihe::string(src);
}

template <typename EnumType>
bool MediaTaiheUtils::GetEnumKeyByValue(int32_t value, typename EnumType::key_t &key)
{
    for (size_t index = 0; index < std::size(EnumType::table); ++index) {
        if (EnumType::table[index] == value) {
            key = static_cast<typename EnumType::key_t>(index);
            return true;
        }
    }
    return false;
}

template
bool MediaTaiheUtils::GetEnumKeyByValue<VideoScaleType>(int32_t value, typename VideoScaleType::key_t &key);
template
bool MediaTaiheUtils::GetEnumKeyByValue<StateChangeReason>(int32_t value, typename StateChangeReason::key_t &key);

ani_object MediaTaiheUtils::ToBusinessError(ani_env *env, int32_t code, const std::string &message)
{
    ani_object err {};
    ani_class cls {};
    CHECK_AND_RETURN_RET_LOG(ANI_OK != env->FindClass(CLASS_NAME_BUSINESSERROR, &cls), err,
        "find class %{public}s failed", CLASS_NAME_BUSINESSERROR);
    ani_method ctor {};
    CHECK_AND_RETURN_RET_LOG(ANI_OK != env->Class_FindMethod(cls, "<ctor>", ":V", &ctor), err,
        "find method BusinessError constructor failed");
    ani_object error {};
    CHECK_AND_RETURN_RET_LOG(ANI_OK != env->Object_New(cls, ctor, &error), err,
        "new object %{public}s failed", CLASS_NAME_BUSINESSERROR);
    CHECK_AND_RETURN_RET_LOG(
        ANI_OK != env->Object_SetPropertyByName_Double(error, "code", static_cast<ani_double>(code)), err,
        "set property BusinessError.code failed");
    ani_string messageRef {};
    CHECK_AND_RETURN_RET_LOG(ANI_OK != env->String_NewUTF8(message.c_str(), message.size(), &messageRef), err,
        "new message string failed");
    CHECK_AND_RETURN_RET_LOG(
        ANI_OK != env->Object_SetPropertyByName_Ref(error, "message", static_cast<ani_ref>(messageRef)), err,
        "set property BusinessError.message failed");
    return error;
}

ani_object MediaTaiheUtils::CreateAudioRendererInfo(ani_env *env,
    OHOS::AudioStandard::AudioRendererInfo &audioRendererInfo)
{
    static const char *className = "L@ohos/multimedia/media/audio/AudioRendererInfo";
    ani_class cls {};
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className, &cls) == ANI_OK, nullptr,
        "Failed to find class: %{public}s", className);
    ani_method ctorMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", nullptr, &ctorMethod) == ANI_OK, nullptr,
        "Failed to find method: <ctor>");
    ani_object aniObject {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, ctorMethod, &aniObject) == ANI_OK,
        nullptr, "Call method <ctor> failed.");

    ani_method contentSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>content", nullptr, &contentSetter) == ANI_OK, nullptr,
        "Failed to find method: <set>content");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, contentSetter,
        (ani_int)audioRendererInfo.contentType) == ANI_OK, nullptr, "<set>content fail");

    ani_method usageSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>usage", nullptr, &usageSetter) == ANI_OK, nullptr,
        "Failed to find method: <set>usage");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, usageSetter,
        (ani_int)audioRendererInfo.streamUsage) == ANI_OK, nullptr, "<set>usage fail");

    ani_method rendererFlagsSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>rendererFlags", nullptr, &rendererFlagsSetter) == ANI_OK,
        nullptr, "Failed to find method: <set>rendererFlags");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, rendererFlagsSetter,
        (ani_int)audioRendererInfo.rendererFlags) == ANI_OK, nullptr, "<set>rendererFlags fail");
    
    ani_method volumeModeSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>volumeMode", nullptr, &volumeModeSetter) == ANI_OK,
        nullptr, "Failed to find method: <set>rendererFlags");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, volumeModeSetter,
        (ani_int)audioRendererInfo.volumeMode) == ANI_OK, nullptr, "<set>volumeMode fail");
    return aniObject;
}

void MediaTaiheUtils::ParseAudioRendererInfo(ani_env *env, ani_object src,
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

void MediaTaiheUtils::ToAniEnum(ani_env *env, OHOS::AudioStandard::InterruptMode value, ani_enum_item &aniEnumItem)
{
    CHECK_AND_RETURN_LOG(env != nullptr, "Invalid env");

    auto it = TAIHE_INTERRUPTMODE_INDEX_MAP.find(value);
    CHECK_AND_RETURN_LOG(it != TAIHE_INTERRUPTMODE_INDEX_MAP.end(), "Unsupport enum: %{public}d", value);
    ani_int enumIndex = static_cast<ani_int>(it->second);
    static const char *className = "L@ohos/multimedia/audio/audio/InterruptMode;";
    ani_enum aniEnum {};
    CHECK_AND_RETURN_LOG(env->FindEnum(className, &aniEnum), "Find Enum Fail");
    CHECK_AND_RETURN_LOG(env->Enum_GetEnumItemByIndex(aniEnum, enumIndex, &aniEnumItem), "Find Enum item Fail");
}
}
}