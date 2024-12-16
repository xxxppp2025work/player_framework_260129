/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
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

#include "account_observer.h"
#include "media_log.h"
#include "media_errors.h"
#include "os_account_manager.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_SCREENCAPTURE, "AccountObserver"};
}
using namespace OHOS;
namespace OHOS {
namespace Media {

AccountObserver& AccountObserver::GetInstance()
{
    static AccountObserver instance;
    instance.Init();
    return instance;
}

AccountObserver::AccountObserver(): taskQue_("AccObserver")
{
    (void)taskQue_.Start();
    MEDIA_LOGI("0x%{public}06" PRIXPTR " Instances create", FAKE_POINTER(this));
}

AccountObserver::~AccountObserver()
{
    UnregisterObserver();
    (void)taskQue_.Stop();
    MEDIA_LOGI("0x%{public}06" PRIXPTR " Instances destroy", FAKE_POINTER(this));
}

bool AccountObserver::RegisterAccountObserverCallBack(std::weak_ptr<AccountObserverCallBack> callback)
{
    MEDIA_LOGI("AccountObserver::RegisterAccountObserverCallBack START.");
    std::unique_lock<std::mutex> lock(mutex_);
    auto task = std::make_shared<TaskHandler<bool>>([&, this] {
        auto callbackPtr = callback.lock();
        if (callbackPtr) {
            accountObserverCallBacks_.push_back(callback);
            return true;
        }
        MEDIA_LOGI("0x%{public}06" PRIXPTR "AccountObserver CallBack is null", FAKE_POINTER(this));
        return false;
    });
    int32_t ret = taskQue_.EnqueueTask(task);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, false, "RegisterAccountObserverCallBack: EnqueueTask failed.");

    auto result = task->GetResult();
    CHECK_AND_RETURN_RET_LOG(result.HasResult(), false, "RegisterAccountObserverCallBack: GetResult failed.");
    MEDIA_LOGI("AccountObserver::RegisterAccountObserverCallBack vecSize: %{public}d",
        static_cast<int32_t>(accountObserverCallBacks_.size()));
    return result.Value();
}

void AccountObserver::UnregisterAccountObserverCallBack(std::weak_ptr<AccountObserverCallBack> callback)
{
    MEDIA_LOGI("AccountObserver::UnregisterAccountObserverCallBack START.");
    std::unique_lock<std::mutex> lock(mutex_);
    auto task = std::make_shared<TaskHandler<void>>([&, this] {
        for (auto iter = accountObserverCallBacks_.begin(); iter != accountObserverCallBacks_.end();) {
            if ((*iter).lock() == callback.lock()) {
                iter = accountObserverCallBacks_.erase(iter);
                MEDIA_LOGI("0x%{public}06" PRIXPTR "UnregisterAccountObserverCallBack",
                    FAKE_POINTER((*iter).lock().get()));
            } else {
                iter++;
            }
        }
        MEDIA_LOGI("UnregisterAccountObserverCallBack END. accountObserverCallBacks_.size(): %{public}d",
            static_cast<int32_t>(accountObserverCallBacks_.size()));
    });
    (void)taskQue_.EnqueueTask(task);
    MEDIA_LOGI("AccountObserver::UnregisterAccountObserverCallBack END.");
}

void AccountObserver::GetCurAccObserver(std::vector<std::shared_ptr<AccountObserverCallBack>>& accObserverCbsTmp)
{
    for (auto iter = accountObserverCallBacks_.begin(); iter != accountObserverCallBacks_.end(); iter++) {
        accObserverCbsTmp.push_back((*iter).lock());
    }
    MEDIA_LOGI("GetCurAccObserver END. accObserverCbsTmp: %{public}d, accountObserverCallBacks_: %{public}d",
        static_cast<int32_t>(accObserverCbsTmp.size()), static_cast<int32_t>(accountObserverCallBacks_.size()));
}

bool AccountObserver::OnAccountsSwitch()
{
    MEDIA_LOGI("OnAccountsSwitch START.");
    std::vector<std::shared_ptr<AccountObserverCallBack>> accObserverCbsTmp;
    GetCurAccObserver(accObserverCbsTmp);
    
    bool ret = true;
    for (auto iter = accObserverCbsTmp.begin(); iter != accObserverCbsTmp.end(); iter++) {
        MEDIA_LOGD("0x%{public}06" PRIXPTR "OnAccountsSwitch", FAKE_POINTER((*iter).get()));
        if (*iter) {
            MEDIA_LOGD("0x%{public}06" PRIXPTR "Stop and Release CallBack", FAKE_POINTER((*iter).get()));
            ret &= (*iter)->StopAndRelease(AVScreenCaptureStateCode::SCREEN_CAPTURE_STATE_STOPPED_BY_USER_SWITCHES);
            CHECK_AND_RETURN_RET_LOG(ret, false, "OnAccountsSwitch StopAndRelease failed.");
        }
    }

    std::unique_lock<std::mutex> lock(mutex_);
    accObserverCbsTmp.clear();
    accountObserverCallBacks_.clear();
    return true;
}

bool AccountObserver::Init()
{
    if (isAccountListenerDied_.load()) {
        MEDIA_LOGI("0x%{public}06" PRIXPTR " AccountObserver Init, Register Observer", FAKE_POINTER(this));
        UnregisterObserver();
        if (RegisterObserver()) {
            isAccountListenerDied_.store(false);
        }
    } else {
        MEDIA_LOGI("AccountObserver exist : %{public}d", isAccountListenerDied_.load());
    }
    return true;
}

bool AccountObserver::RegisterObserver()
{
    MEDIA_LOGI("AccountObserver Register");
    std::unique_lock<std::mutex> lock(mutex_);
    AccountSA::OsAccountSubscribeInfo osAccountSubscribeInfo;
    osAccountSubscribeInfo.SetOsAccountSubscribeType(AccountSA::OS_ACCOUNT_SUBSCRIBE_TYPE::SWITCHED);
    osAccountSubscribeInfo.SetName("ScreenCaptureAccountSubscriber");
    accountListener_ = std::make_shared<AccountListener>(osAccountSubscribeInfo);
    if (accountListener_ == nullptr) {
        MEDIA_LOGE("make AccountListener failed");
        return false;
    }
    ErrCode errCode = AccountSA::OsAccountManager::SubscribeOsAccount(accountListener_);
    CHECK_AND_RETURN_RET_LOG(errCode == ERR_OK, false, "subscribe failed, error code: %{public}d", errCode);

    return true;
}

void AccountObserver::UnregisterObserver()
{
    MEDIA_LOGI("AccountObserver Unregister");
    std::unique_lock<std::mutex> lock(mutex_);
    if (accountListener_) {
        AccountSA::OsAccountManager::UnsubscribeOsAccount(accountListener_);
    }
    isAccountListenerDied_.store(true);
}
} // namespace Media
} // namespace OHOS