/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <unistd.h>
#include <sys/stat.h>
#include "screen_capture_server_function_unittest.h"
#include "ui_extension_ability_connection.h"
#include "image_source.h"
#include "image_type.h"
#include "pixel_map.h"
#include "media_log.h"
#include "media_errors.h"
#include "media_utils.h"
#include "uri_helper.h"
#include "media_dfx.h"
#include "scope_guard.h"
#include "param_wrapper.h"

using namespace testing::ext;
using namespace OHOS::Media::ScreenCaptureTestParam;
using namespace OHOS::Media;

namespace OHOS {
namespace Media {

HWTEST_F(ScreenCaptureServerFunctionTest, ScreenCaptureRecorder_001, TestSize.Level2)
{
    std::shared_ptr<ScreenCaptureServer> screenCaptureServer_;
    std::shared_ptr<IScreenCaptureService> tempServer_ = ScreenCaptureServer::Create();
    screenCaptureServer_ = std::static_pointer_cast<ScreenCaptureServer>(tempServer_);
    RecorderInfo recorderInfo;
    int outputFd = open("/data/test/media/screen_capture_recorder_001.mp4", O_RDWR);
    recorderInfo.url = "fd://" + std::to_string(outputFd);
    recorderInfo.fileFormat = "mp4";
    SetValidConfigFile(recorderInfo);
    screenCaptureServer_->SetScreenCaptureCallback(nullptr);
    screenCaptureServer_->SetCaptureMode(config_.captureMode);
    screenCaptureServer_->SetDataType(config_.dataType);
    screenCaptureServer_->SetRecorderInfo(config_.recorderInfo);
    screenCaptureServer_->SetOutputFile(outputFd);
    screenCaptureServer_->InitAudioEncInfo(config_.audioInfo.audioEncInfo);
    screenCaptureServer_->InitAudioCap(config_.audioInfo.micCapInfo);
    screenCaptureServer_->InitAudioCap(config_.audioInfo.innerCapInfo);
    screenCaptureServer_->InitVideoEncInfo(config_.videoInfo.videoEncInfo);
    screenCaptureServer_->InitVideoCap(config_.videoInfo.videoCapInfo);
    int32_t ret = screenCaptureServer_->StartScreenCapture(true);
    ASSERT_EQ(ret, MSERR_OK);
    sleep(RECORDER_TIME);
    screenCaptureServer_->StopScreenCapture();
    screenCaptureServer_->Release();
    close(outputFd);
}
} // Media
} // OHOS