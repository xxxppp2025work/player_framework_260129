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

#include <map>
#include <string>
#include "media_errors.h"
#include "media_log.h"
#include "media_dfx.h"
#include "avscreen_capture_callback_taihe.h"

using namespace ANI::Media;
using namespace OHOS::Media;

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_RECORDER, "AVScreenCaptureTaihe"};
}

namespace ANI::Media {
AVScreenCaptureRecorderImpl::AVScreenCaptureRecorderImpl()
{
    screenCapture_ = ScreenCaptureFactory::CreateScreenCapture();
    screenCaptureCb_ = std::make_shared<AVScreenCaptureCallback>();
    (void)screenCapture_->SetScreenCaptureCallback(screenCaptureCb_);
}

AVScreenCaptureRecorder CreateAVScreenCaptureRecorderSync()
{
    MediaTrace trace("AVScreenCapture::CreateAVScreenRecorder");
    return make_holder<AVScreenCaptureRecorderImpl, AVScreenCaptureRecorder>();
}

RetInfo GetReturnInfo(int32_t errCode, const std::string &operate, const std::string &param,
    const std::string &add = "")
{
    MEDIA_LOGE("failed to %{public}s, param %{public}s, errCode = %{public}d",
        operate.c_str(), param.c_str(), errCode);
    MediaServiceExtErrCodeAPI9 err = MSErrorToExtErrorAPI9(static_cast<MediaServiceErrCode>(errCode));
    
    std::string message;
    if (err == MSERR_EXT_API9_INVALID_PARAMETER) {
        message = MSExtErrorAPI9ToString(err, param, "") + add;
    } else {
        message = MSExtErrorAPI9ToString(err, operate, "") + add;
    }

    MEDIA_LOGE("errCode: %{public}d, errMsg: %{public}s", err, message.c_str());
    return RetInfo(err, message);
}

RetInfo AVScreenCaptureRecorderImpl::Release()
{
    int32_t ret = screenCapture_->Release();
    CHECK_AND_RETURN_RET(ret == MSERR_OK, GetReturnInfo(ret, "Release", ""));
    return RetInfo(MSERR_EXT_API9_OK, "");
}

void AVScreenCaptureRecorderImpl::ReleaseSync()
{
    MediaTrace trace("AVScreenCapture::Release");
    RetInfo ret(MSERR_EXT_API9_OPERATE_NOT_PERMIT, "");
    ret = Release();
    if (ret.first != MSERR_EXT_API9_OK) {
        set_business_error(ret.first, ret.second);
    }
}

void AVScreenCaptureRecorderImpl::OnError(callback_view<void(uintptr_t)> callback)
{
    MediaTrace trace("AVScreenCaptureRecorderImpl::OnError");
    MEDIA_LOGI("OnError Start");

    std::string callbackName = AVScreenCaptureEvent::EVENT_ERROR;
    ani_env *env = get_env();
    std::shared_ptr<taihe::callback<void(uintptr_t)>> taiheCallback =
            std::make_shared<taihe::callback<void(uintptr_t)>>(callback);
    std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);

    std::shared_ptr<AutoRef> autoRef = std::make_shared<AutoRef>(env, cacheCallback);
    SetCallbackReference(callbackName, autoRef);
    MEDIA_LOGI("OnError End");
}

void AVScreenCaptureRecorderImpl::OffError(optional_view<callback<void(uintptr_t)>> callback)
{
    MediaTrace trace("AVScreenCaptureRecorderImpl::OffError");
    MEDIA_LOGI("OffError Start");

    std::string callbackName = AVScreenCaptureEvent::EVENT_ERROR;

    CancelCallbackReference(callbackName);
    MEDIA_LOGI("OffError End");
}
void AVScreenCaptureRecorderImpl::OnStateChange(
    callback_view<void(ohos::multimedia::media::AVScreenCaptureStateCode)> callback)
{
    MediaTrace trace("AVScreenCaptureRecorderImpl::OnStateChange");
    MEDIA_LOGI("OnStateChange Start");

    std::string callbackName = AVScreenCaptureEvent::EVENT_STATE_CHANGE;
    ani_env *env = get_env();
    std::shared_ptr<taihe::callback<void(ohos::multimedia::media::AVScreenCaptureStateCode)>> taiheCallback =
            std::make_shared<taihe::callback<void(ohos::multimedia::media::AVScreenCaptureStateCode)>>(callback);
    std::shared_ptr<uintptr_t> cacheCallback = std::reinterpret_pointer_cast<uintptr_t>(taiheCallback);

    std::shared_ptr<AutoRef> autoRef = std::make_shared<AutoRef>(env, cacheCallback);
    SetCallbackReference(callbackName, autoRef);
    MEDIA_LOGI("OnError End");
}

void AVScreenCaptureRecorderImpl::OffStateChange(
    optional_view<callback<void(ohos::multimedia::media::AVScreenCaptureStateCode)>> callback)
{
    MediaTrace trace("AVScreenCaptureRecorderImpl::OffStateChange");
    MEDIA_LOGI("OffStateChange Start");

    std::string callbackName = AVScreenCaptureEvent::EVENT_STATE_CHANGE;

    CancelCallbackReference(callbackName);
    MEDIA_LOGI("OffStateChange End");
}

void AVScreenCaptureRecorderImpl::SetCallbackReference(const std::string &callbackName, std::shared_ptr<AutoRef> ref)
{
    eventCbMap_[callbackName] = ref;
    CHECK_AND_RETURN_LOG(screenCaptureCb_ != nullptr, "screenCaptureCb_ is nullptr!");
    auto taiheCb = std::static_pointer_cast<AVScreenCaptureCallback>(screenCaptureCb_);
    taiheCb->SaveCallbackReference(callbackName, ref);
}

void AVScreenCaptureRecorderImpl::CancelCallbackReference(const std::string &callbackName)
{
    CHECK_AND_RETURN_LOG(screenCaptureCb_ != nullptr, "screenCaptureCb_ is nullptr!");
    auto taiheCb = std::static_pointer_cast<AVScreenCaptureCallback>(screenCaptureCb_);
    taiheCb->CancelCallbackReference(callbackName);
    eventCbMap_[callbackName] = nullptr;
}

} // namespace ANI::Media

TH_EXPORT_CPP_API_CreateAVScreenCaptureRecorderSync(CreateAVScreenCaptureRecorderSync);