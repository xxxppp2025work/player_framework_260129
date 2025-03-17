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

#include "system_sound_manager_proxy.h"

#include "string_ex.h"
#include "parameters.h"
#include "ipc_skeleton.h"
#include "system_sound_log.h"
#include "iservice_registry.h"

namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_AUDIO_NAPI, "SystemSoundManagerProxy"};
}

namespace OHOS {
namespace Media {

const int32_t ERROR = -1;
const int32_t NO_ERROR = 0;

SystemSoundManagerProxy::SystemSoundManagerProxy()
{
    GetAudioDescriptor();
}

SystemSoundManagerProxy& SystemSoundManagerProxy::GetInstance()
{
    static SystemSoundManagerProxy ssManagerProxy;
    return ssManagerProxy;
}

void SystemSoundManagerProxy::GetAudioDescriptor()
{
    extServiceAudio_ = OHOS::system::GetParameter(EXT_SERVICE_AUDIO, "");
}

int32_t SystemSoundManagerProxy::SetExtRingToneUri(const std::string &uri, const std::string &title, int32_t toneType)
{
    int32_t callingUid = IPCSkeleton::GetCallingUid();
    if (callingUid == EXT_PROXY_UID) {
        MEDIA_LOGW("Calling from EXT, not need to SetExtRingToneUri.");
        return NO_ERROR;
    }

    if (extServiceAudio_ == "") {
        MEDIA_LOGW("The EXT is null.");
        return NO_ERROR;
    }

    MEDIA_LOGI("SetExtRingToneUri: toneType %{public}d, title %{public}s, uri %{public}s",
        toneType, title.c_str(), uri.c_str());
    auto samgr = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    CHECK_AND_RETURN_RET_LOG(samgr != nullptr, ERROR, "SystemAbilityManager init failed.");
    sptr<IRemoteObject> object = samgr->GetSystemAbility(EXT_PROXY_SID);
    CHECK_AND_RETURN_RET_LOG(object != nullptr, ERROR, "object is nullptr.");

    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_ASYNC);
    CHECK_AND_RETURN_RET_LOG(data.WriteInterfaceToken(Str8ToStr16(extServiceAudio_)), ERROR, "write desc failed.");
    CHECK_AND_RETURN_RET_LOG(data.WriteString(uri), ERROR, "write uri failed.");
    CHECK_AND_RETURN_RET_LOG(data.WriteString(title), ERROR, "write title failed.");
    CHECK_AND_RETURN_RET_LOG(data.WriteInt32(toneType), ERROR, "write toneType failed.");

    int32_t ret = 0;
    ret = object->SendRequest(CMD_SET_EXT_RINGTONE_URI, data, reply, option);
    CHECK_AND_RETURN_RET_LOG(ret == NO_ERROR, ERROR, "request failed, error code:%{public}d", ret);

    ret = reply.ReadInt32();
    CHECK_AND_RETURN_RET_LOG(ret == NO_ERROR, ERROR, "reply failed, error code:%{public}d", ret);

    return NO_ERROR;
}
} // namesapce AudioStandard
} // namespace OHOS
