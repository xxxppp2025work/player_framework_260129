/*
Copyright (c) 2025 Huawei Device Co., Ltd.
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at
http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/
#include "avscreencaptureservicestub_fuzzer.h"
#include <cmath>
#include <iostream>
#include "string_ex.h"
#include "directory_ex.h"
#include <unistd.h>
#include "media_server.h"
#include "media_parcel.h"
#include "stub_common.h"
#include "test_template.h"

using namespace std;
using namespace OHOS;
using namespace Media;
namespace OHOS {
namespace Media {
AvScreenCaptureServiceStubFuzzer::AvScreenCaptureServiceStubFuzzer()
{
}

AvScreenCaptureServiceStubFuzzer::~AvScreenCaptureServiceStubFuzzer()
{
}

const int32_t SYSTEM_ABILITY_ID = 3002;
const bool RUN_ON_CREATE = false;
const uint32_t MAX_LINE_COLOR_RGB = 0x00ffffff;
const uint32_t MIN_LINE_COLOR_ARGB = 0xff000000;
const uint32_t SET_HIGH_LIGHT_MODE = 30;
const uint32_t PRESENT_PICKER = 31;
const uint32_t EXCLUDE_PICKER_WINDOWS = 32;
const uint32_t SET_PICKER_MODE = 33;
const uint32_t MAX_LINE_THICKNESS = 8;
const uint32_t MIN_LINE_THICKNESS = 1;

sptr<IRemoteStub<IStandardScreenCaptureService>> AvScreenCaptureServiceStubFuzzer::GetScreenCaptureStub()
{
    std::shared_ptr<MediaServer> mediaServer =
        std::make_shared<MediaServer>(SYSTEM_ABILITY_ID, RUN_ON_CREATE);
    sptr<IRemoteObject> listener = new(std::nothrow) MediaListenerStubFuzzer();
    sptr<IRemoteObject> screen_capture = mediaServer->GetSubSystemAbility(
        IStandardMediaService::MediaSystemAbility::MEDIA_SCREEN_CAPTURE, listener);
    if (screen_capture == nullptr) {
        return nullptr;
    }
    sptr<IRemoteStub<IStandardScreenCaptureService>> screen_capture_Stub =
        iface_cast<IRemoteStub<IStandardScreenCaptureService>>(screen_capture);
    return screen_capture_Stub;
}

void AvScreenCaptureServiceStubFuzzer::SetCaptureAreaHighlightStub(
    sptr<IRemoteStub<IStandardScreenCaptureService>> screencaptureStub, uint32_t lineThickness, uint32_t lineColor)
{
    int32_t mode = 0;
    MessageParcel msg;
    msg.WriteInterfaceToken(screencaptureStub->GetDescriptor());
    msg.WriteUint32(lineThickness);
    msg.WriteUint32(lineColor);
    msg.WriteInt32(mode);
    MessageParcel reply;
    MessageOption option;
    screencaptureStub->OnRemoteRequest(SET_HIGH_LIGHT_MODE, msg, reply, option);
}

void AvScreenCaptureServiceStubFuzzer::SetCapturePresentPickerStub(
    sptr<IRemoteStub<IStandardScreenCaptureService>> screencaptureStub)
{
    MessageParcel msg;
    msg.WriteInterfaceToken(screencaptureStub->GetDescriptor());
    MessageParcel reply;
    MessageOption option;
    screencaptureStub->OnRemoteRequest(PRESENT_PICKER, msg, reply, option);
}

void AvScreenCaptureServiceStubFuzzer::SetCapturePickerModeStub(
    sptr<IRemoteStub<IStandardScreenCaptureService>> screencaptureStub)
{
    int32_t mode = 0;
    MessageParcel msg;
    msg.WriteInterfaceToken(screencaptureStub->GetDescriptor());
    msg.WriteInt32(mode);
    MessageParcel reply;
    MessageOption option;
    screencaptureStub->OnRemoteRequest(SET_PICKER_MODE, msg, reply, option);
}

void AvScreenCaptureServiceStubFuzzer::ExcludePickerWindowsStub(
    sptr<IRemoteStub<IStandardScreenCaptureService>> screencaptureStub)
{
    std::vector<int32_t> windowIDs = {101, 102, 103};
    MessageParcel msg;
    msg.WriteInterfaceToken(screencaptureStub->GetDescriptor());
    msg.WriteInt32Vector(windowIDs);
    MessageParcel reply;
    MessageOption option;
    screencaptureStub->OnRemoteRequest(EXCLUDE_PICKER_WINDOWS, msg, reply, option);
}

bool AvScreenCaptureServiceStubFuzzer::FuzzAvScreenCaptureServiceStub(uint8_t *data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    g_baseFuzzData = data;
    g_baseFuzzSize = size;
    g_baseFuzzPos = 0;
    constexpr uint32_t recorderTime = 3000;
    sptr<IRemoteStub<IStandardScreenCaptureService>> screen_capture_Stub = GetScreenCaptureStub();
    if (screen_capture_Stub == nullptr) {
        return false;
    }
    screen_capture_Stub->SetMicrophoneEnabled(true);
    screen_capture_Stub->SetCanvasRotation(true);
    int32_t fd = GetData<int32_t>();
    screen_capture_Stub->SetOutputFile(fd);
    screen_capture_Stub->SetAndCheckLimit();
    screen_capture_Stub->SetAndCheckLimit();
    screen_capture_Stub->ShowCursor(true);
    int32_t frameRate = GetData<int32_t>();
    screen_capture_Stub->SetMaxVideoFrameRate(frameRate);


    uint32_t lineThickness = GetData<uint32_t>() % MAX_LINE_THICKNESS + MIN_LINE_THICKNESS;
    uint32_t lineColor = GetData<uint32_t>();
    if (lineColor > MAX_LINE_COLOR_RGB  && lineColor < MIN_LINE_COLOR_ARGB) {
        return false;
    }
    SetCaptureAreaHighlightStub(screen_capture_Stub, lineThickness, lineColor);
    ExcludePickerWindowsStub(screen_capture_Stub);

    screen_capture_Stub->StartScreenCapture(true);
    sleep(recorderTime);
    SetCapturePresentPickerStub(screen_capture_Stub);
    screen_capture_Stub->StopScreenCapture();
    screen_capture_Stub->Release();
    return true;
}
} // namespace Media

bool FuzzTestAvScreenCaptureServiceStub(uint8_t *data, size_t size)
{
    if (data == nullptr) {
        return true;
    }

    AvScreenCaptureServiceStubFuzzer testScreenCapture;
    return testScreenCapture.FuzzAvScreenCaptureServiceStub(data, size);
}
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(uint8_t *data, size_t size)
{
    /* Run your code on data */
    OHOS::FuzzTestAvScreenCaptureServiceStub(data, size);
    return 0;
}