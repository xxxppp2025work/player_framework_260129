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
#ifndef AVSCREEN_CAPTURE_TAIHE_H
#define AVSCREEN_CAPTURE_TAIHE_H

#include "ohos.multimedia.media.proj.hpp"
#include "ohos.multimedia.media.impl.hpp"
#include "taihe/runtime.hpp"
#include "media_ani_common.h"
#include "screen_capture.h"
#include "screen_capture_controller.h"

namespace ANI::Media {
using namespace taihe;
using namespace ohos::multimedia::media;
using namespace OHOS::Media;

namespace AVScreenCaptureEvent {
    const std::string EVENT_STATE_CHANGE = "stateChange";
    const std::string EVENT_ERROR = "error";
}

using RetInfo = std::pair<int32_t, std::string>;

class AVScreenCaptureRecorderImpl {
public:
    AVScreenCaptureRecorderImpl();
    RetInfo Release();
    void ReleaseSync();

    void OnError(callback_view<void(uintptr_t)> callback);
    void OffError(optional_view<callback<void(uintptr_t)>> callback);

    void OnStateChange(callback_view<void(ohos::multimedia::media::AVScreenCaptureStateCode)> callback);
    void OffStateChange(optional_view<callback<void(ohos::multimedia::media::AVScreenCaptureStateCode)>> callback);

    void SetCallbackReference(const std::string &callbackName, std::shared_ptr<AutoRef> ref);
    void CancelCallbackReference(const std::string &callbackName);
    friend AVScreenCaptureRecorder CreateAVScreenCaptureRecorderSync();
private:
    std::shared_ptr<ScreenCapture> screenCapture_ = nullptr;
    std::shared_ptr<ScreenCaptureCallBack> screenCaptureCb_ = nullptr;
    std::map<std::string, std::shared_ptr<AutoRef>> eventCbMap_;
};
}
#endif // AVSCREEN_CAPTURE_TAIHE_H