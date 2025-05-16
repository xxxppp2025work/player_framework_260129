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
template
bool MediaTaiheUtils::GetEnumKeyByValue<BufferingInfoType>(int32_t value, typename BufferingInfoType::key_t &key);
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
    static const char *className = "L@ohos/multimedia/audio/audio/AudioRendererInfo";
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
    static const char *className = "L@ohos/multimedia/audio/audio/AudioRendererInfo";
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

ani_object MediaTaiheUtils::CreateInterruptEvent(ani_env *env, OHOS::AudioStandard::InterruptEvent &InterruptEvent)
{
    ani_class cls {};
    static const char *className = "L@ohos/multiaudio/audio/audio/InterruptEvent;";
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className, &cls) == ANI_OK, nullptr,
        "Failed to find class: %{public}s", className);
    ani_method ctorMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", nullptr, &ctorMethod) == ANI_OK, nullptr,
        "Failed to find method: <ctor>");
    ani_object aniObject {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, ctorMethod, &aniObject) == ANI_OK, nullptr, "Call method <ctor> failed.");

    ani_method eventTypeSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>eventType", nullptr, &eventTypeSetter) == ANI_OK, nullptr,
        "Failed to find method: <set>eventType");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, eventTypeSetter,
        static_cast<ani_int>(InterruptEvent.eventType)) == ANI_OK, nullptr, "<set>eventType fail");
    
    ani_method forceTypeSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>forceType", nullptr, &forceTypeSetter) == ANI_OK, nullptr,
        "Failed to find method: <set>forceType");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, forceTypeSetter,
        static_cast<ani_int>(InterruptEvent.forceType)) == ANI_OK, nullptr, "<set>forceType fail");    

    ani_method hintTypeSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>hintType", nullptr, &hintTypeSetter) == ANI_OK, nullptr,
        "Failed to find method: <set>hintType");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, hintTypeSetter,
        static_cast<ani_int>(InterruptEvent.hintType)) == ANI_OK, nullptr, "<set>hintType fail");
    return aniObject;
}

ani_object MediaTaiheUtils::CreateMediaKeySystemInfo(ani_env *env, ANI::Media::MediaKeySystemInfo &mediaKeySystemInfo)
{
    ani_class cls {};
    static const char *className = "L@ohos/multimedia/drm/drm/MediaKeySystemInfo;";
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className, &cls) == ANI_OK, nullptr,
        "Failed to find class: %{public}s", className);
    ani_method ctorMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", nullptr, &ctorMethod) == ANI_OK, nullptr,
        "Failed to find method: <ctor>");
    ani_object aniObject {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, ctorMethod, &aniObject) == ANI_OK, nullptr, "Call method <ctor> failed.");

    ani_method uuidSetter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>uuid", nullptr, &uuidSetter) == ANI_OK, nullptr,
        "Failed to find method: <set>uuid");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, uuidSetter,
        ToAniString(env, mediaKeySystemInfo.uuid)) == ANI_OK, nullptr, "<set>uuid fail");
    
    ani_class clsAry {};
    static const std::string classNameAry = "Lescompat/Array;";
    if(env->FindClass(classNameAry.c_str(), &clsAry))
    {
        printf("Can't find Lescompat/Array.");
    }

    ani_method arrayConstructor {};
    if(env->Class_FindMethod(clsAry, "<ctor>", "I:V", &arrayConstructor))
    {
        printf("Can't find method <ctor> in Lescompat/Array.");
    }

    if(env->Object_New(clsAry, arrayConstructor, &aniObject, mediaKeySystemInfo.pssh.size()))
    {
        printf("Call method <ctor> failed.");
    }
    
    ani_method setMethod {};
    if(env->Class_FindMethod(clsAry, "$_set", "ILstd/core/Object;:V", &setMethod))
    {
        printf("Can't find method $_set in Lescompat/Array.");
    }
    for (size_t i = 0; i < mediaKeySystemInfo.pssh.size(); i++) {
        ani_int aniInt = static_cast<ani_int>(mediaKeySystemInfo.pssh[i]);
        if(env->Object_CallMethod_Void(aniObject, setMethod, (ani_int)i, aniInt))
        {
            printf("Call method $_set failed.");
        }
    }
    return aniObject;
}

void MediaTaiheUtils::SetDeviceProperty(ani_env *env, ani_object &aniObject,
        OHOS::AudioStandard::AudioDeviceDescriptor& audioDeviceDescriptor)
{
    static const char *className = "L@ohos/multimedia/audio/audio/AudioDeviceDescriptor";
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
        (ani_int)audioDeviceDescriptor.deviceRole_) == ANI_OK, "<set>deviceRole fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>deviceType", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>deviceType");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)audioDeviceDescriptor.deviceType_) == ANI_OK, "<set>deviceType fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>id", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>id");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)audioDeviceDescriptor.deviceId_) == ANI_OK, "<set>id fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>name", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>name");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        ToAniString(env, audioDeviceDescriptor.deviceName_)) == ANI_OK, "<set>name fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>address", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>address");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        ToAniString(env, audioDeviceDescriptor.macAddress_)) == ANI_OK, "<set>address fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>networkId", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>networkId");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        ToAniString(env, audioDeviceDescriptor.networkId_)) == ANI_OK, "<set>networkId fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>displayName", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>displayName");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        ToAniString(env, audioDeviceDescriptor.displayName_)) == ANI_OK, "<set>displayName fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>interruptGroupId", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>interruptGroupId");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)audioDeviceDescriptor.interruptGroupId_) == ANI_OK, "<set>interruptGroupId fail");
    CHECK_AND_RETURN_LOG(env->Class_FindMethod(cls, "<set>volumeGroupId", nullptr, &Setter) == ANI_OK,
        "Failed to find method: <set>volumeGroupId");
    CHECK_AND_RETURN_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        (ani_int)audioDeviceDescriptor.volumeGroupId_) == ANI_OK, "<set>volumeGroupId fail");
}

ani_object MediaTaiheUtils::SetDeviceInfo(ani_env *env, OHOS::AudioStandard::AudioDeviceDescriptor& audioDeviceDescriptor)
{
    static const char *className = "L@ohos/multimedia/audio/audio/AudioDeviceDescriptor";
    ani_class cls {};
    CHECK_AND_RETURN_RET_LOG(env->FindClass(className, &cls) == ANI_OK, nullptr,
        "Failed to find class: %{public}s", className);
    ani_method ctorMethod {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<ctor>", nullptr, &ctorMethod) == ANI_OK, nullptr,
        "Failed to find method: <ctor>");
    ani_object aniObject {};
    CHECK_AND_RETURN_RET_LOG(env->Object_New(cls, ctorMethod, &aniObject) == ANI_OK, nullptr,
        "Call method <ctor> failed.");
    SetDeviceProperty(env, aniObject, audioDeviceDescriptor);
    ani_method Setter {};
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>sampleRates", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>sampleRates");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>(audioDeviceDescriptor.audioStreamInfo_.samplingRate.begin(),
                audioDeviceDescriptor.audioStreamInfo_.samplingRate.end()))) == ANI_OK,
                nullptr, "<set>sampleRates fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>channelCounts", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>channelCounts");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>(audioDeviceDescriptor.audioStreamInfo_.channels.begin(),
                audioDeviceDescriptor.audioStreamInfo_.channels.end()))) == ANI_OK,
                nullptr, "<set>channelCounts fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>channelMasks", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>channelMasks");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>({audioDeviceDescriptor.channelMasks_}))) == ANI_OK,
                nullptr, "<set>channelMasks fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>channelIndexMasks", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>channelIndexMasks");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>({audioDeviceDescriptor.channelIndexMasks_}))) == ANI_OK,
                nullptr, "<set>channelIndexMasks fail");
    CHECK_AND_RETURN_RET_LOG(env->Class_FindMethod(cls, "<set>encodingTypes", nullptr, &Setter) == ANI_OK, nullptr,
        "Failed to find method: <set>encodingTypes");
    CHECK_AND_RETURN_RET_LOG(env->Object_CallMethod_Void(aniObject, Setter,
        AddArrayInt(env, std::vector<int32_t>({audioDeviceDescriptor.audioStreamInfo_.encoding}))) == ANI_OK,
                nullptr, "<set>encodingTypes fail");
    return aniObject;
}

ani_object MediaTaiheUtils::AddArrayInt(ani_env *env, const std::vector<int32_t> &vec)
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

ani_string MediaTaiheUtils::ToAniString(ani_env *env, const std::string &str)
{
    ani_string aniString;
    if (env->String_NewUTF8(str.c_str(), str.size(), &aniString) != ANI_OK) {
        printf("String_NewUTF8 failed");
    }
    return aniString;
}

void MediaTaiheUtils::ToAniEnum(ani_env *env, OHOS::AudioStandard::InterruptMode value, ani_enum_item &aniEnumItem)
{
    CHECK_AND_RETURN_LOG(env != nullptr, "Invalid env");

    auto it = TAIHE_INTERRUPTMODE_INDEX_MAP.find(value);
    CHECK_AND_RETURN_LOG(it != TAIHE_INTERRUPTMODE_INDEX_MAP.end(), "Unsupport enum: %{public}d", value);
    ani_int enumIndex = static_cast<ani_int>(it->second);
    static const char *className = "L@ohos/multiaudio/audio/audio/InterruptMode;";
    ani_enum aniEnum {};
    CHECK_AND_RETURN_LOG(env->FindEnum(className, &aniEnum) == ANI_OK, "Find Enum Fail");
    CHECK_AND_RETURN_LOG(env->Enum_GetEnumItemByIndex(aniEnum, enumIndex, &aniEnumItem) == ANI_OK, "Find Enum item Fail");
}

uintptr_t MediaTaiheUtils::GetUndefined(ani_env* env)
{
    ani_ref undefinedRef {};
    env->GetUndefined(&undefinedRef);
    ani_object undefinedObject = static_cast<ani_object>(undefinedRef);
    return reinterpret_cast<uintptr_t>(undefinedObject);
}
}
}