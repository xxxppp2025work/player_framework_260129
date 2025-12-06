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

#include "screen_capture_observer_callback.h"
#include "screen_capture_server.h"

namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_SCREENCAPTURE, "ScreenCaptureObserverCallBack"};
}

namespace OHOS::Media {
ScreenCaptureObserverCallBack::ScreenCaptureObserverCallBack(
    std::weak_ptr<ScreenCaptureServer> screenCaptureServer): taskQueObserverCb_("NotifyStopSc")
{
    screenCaptureServer_ = screenCaptureServer;
    taskQueObserverCb_.Start();
    MEDIA_LOGD("0x%{public}06" PRIXPTR " ScreenCaptureObserverCallBack Instances create", FAKE_POINTER(this));
}

bool ScreenCaptureObserverCallBack::StopAndRelease(AVScreenCaptureStateCode state)
{
    MEDIA_LOGI("ScreenCaptureObserverCallBack::StopAndRelease");
    auto scrServer = screenCaptureServer_.lock();
    if (scrServer && !scrServer->IsTelInCallSkipList()) {
        if (scrServer->GetSCServerCaptureState() == AVScreenCaptureState::STOPPED) {
            MEDIA_LOGI("StopAndRelease repeat, capture is STOPPED.");
            return true;
        }
        scrServer->StopScreenCaptureByEvent(state);
        scrServer->Release();
    }
    return true;
}

bool ScreenCaptureObserverCallBack::NotifyStopAndRelease(AVScreenCaptureStateCode state)
{
    MEDIA_LOGI("ScreenCaptureObserverCallBack::NotifyStopAndRelease START.");
    auto task = std::make_shared<TaskHandler<void>>([&, this, state] {
        StopAndRelease(state);
    });
    int32_t res = taskQueObserverCb_.EnqueueTask(task);
    CHECK_AND_RETURN_RET_LOG(res == MSERR_OK, false, "NotifyStopAndRelease EnqueueTask failed.");
    return true;
}

#ifdef SUPPORT_CALL
bool ScreenCaptureObserverCallBack::TelCallStateUpdated(bool isInCall)
{
    MEDIA_LOGI("ScreenCaptureObserverCallBack::TelCallStateUpdated InCall:%{public}d", isInCall);
    auto scrServer = screenCaptureServer_.lock();
    if (scrServer && !scrServer->IsTelInCallSkipList()) {
        if (scrServer->GetSCServerCaptureState() == AVScreenCaptureState::STOPPED) {
            MEDIA_LOGI("TelCallStateUpdated: capture is STOPPED.");
            return true;
        }
        scrServer->TelCallStateUpdated(isInCall);
    }
    return true;
}

bool ScreenCaptureObserverCallBack::NotifyTelCallStateUpdated(bool isInCall)
{
    MEDIA_LOGD("ScreenCaptureObserverCallBack::NotifyTelCallStateUpdated START InCall:%{public}d", isInCall);
    auto task = std::make_shared<TaskHandler<void>>([&, this, isInCall] {
        TelCallStateUpdated(isInCall);
    });
    int32_t res = taskQueObserverCb_.EnqueueTask(task);
    CHECK_AND_RETURN_RET_LOG(res == MSERR_OK, false, "NotifyTelCallStateUpdated EnqueueTask failed.");
    return true;
}
#endif

void ScreenCaptureObserverCallBack::Release()
{
    std::lock_guard<std::mutex> lock(mutex_);
    taskQueObserverCb_.Stop();
}

ScreenCaptureObserverCallBack::~ScreenCaptureObserverCallBack()
{
    std::lock_guard<std::mutex> lock(mutex_);
    MEDIA_LOGD("0x%{public}06" PRIXPTR " Instances destroy", FAKE_POINTER(this));
}
}