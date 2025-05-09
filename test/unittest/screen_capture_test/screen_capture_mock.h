/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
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
#ifndef SCREEN_CAPTURE_MOCK_H
#define SCREEN_CAPTURE_MOCK_H

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <securec.h>
#include <string>
#include <thread>
#include <cstdio>
#include "avbuffer.h"
#include "gtest/gtest.h"
#include "screen_capture.h"
#include "screen_capture_controller.h"
#include "unittest_log.h"
#include "media_errors.h"
#include "display_manager.h"
#include "screen_manager.h"
#include "external_window.h"
#include "screen_capture_monitor.h"

namespace OHOS {
namespace Media {
namespace ScreenCaptureTestParam {
    constexpr uint32_t RECORDER_TIME = 2;
    constexpr uint32_t RECORDER_TIME_5 = 5;
    constexpr double EXCESS_RATE = 1.2;
} // namespace ScreenCaptureTestParam

class ScreenCaptureCallBackMock : public NoCopyable {
public:
    virtual void OnError(int32_t errorCode) = 0;
    virtual void OnAudioBufferAvailable(bool isReady, AudioCaptureSourceType type) = 0;
    virtual void OnVideoBufferAvailable(bool isReady) = 0;
    virtual void OnStateChange(AVScreenCaptureStateCode stateCode) = 0;
    virtual void OnDisplaySelected(uint64_t displayId) = 0;
    virtual void OnError(int32_t errorCode, void *userData)
    {
        (void)errorCode;
        (void)userData;
    }
    virtual void OnBufferAvailable(const std::shared_ptr<AVBuffer> buffer,
        AVScreenCaptureBufferType bufferType, int64_t timestamp) = 0;
};

class ScreenCaptureMonitorListenerMock : public ScreenCaptureMonitor::ScreenCaptureMonitorListener {
public:
    ScreenCaptureMonitorListenerMock(std::string name):name_(name) {}
    ~ScreenCaptureMonitorListenerMock() = default;
    void OnScreenCaptureStarted(int32_t pid) override;
    void OnScreenCaptureFinished(int32_t pid) override;
    int stateFlag_ = 0;
    std::string name_ = "ScreenCaptureMonitor";
};

class ScreenCaptureMock {
public:
    virtual ~ScreenCaptureMock() = default;
    virtual int32_t SetScreenCaptureCallback(const std::shared_ptr<ScreenCaptureCallBackMock>& callback,
        const bool isErrorCallBackEnabled = false, const bool isDataCallBackEnabled = false,
        const bool isStateChangeCallBackEnabled = false) = 0;
    virtual int32_t Init(AVScreenCaptureConfig config) = 0;
    virtual int32_t StartScreenCapture() = 0;
    virtual int32_t StartScreenCaptureWithSurface(const std::any& value) = 0;
    virtual int32_t StopScreenCapture() = 0;
    virtual int32_t StartScreenRecording() = 0;
    virtual int32_t StopScreenRecording() = 0;
    virtual int32_t Release() = 0;
    virtual int32_t SetMicrophoneEnabled(bool isMicrophone) = 0;
    virtual int32_t SetCanvasRotation(bool canvasRotation) = 0;
    virtual int32_t SkipPrivacyMode(int32_t *windowIDs, int32_t windowCount) = 0;
    virtual int32_t ResizeCanvas(int32_t width, int32_t height) = 0;
    virtual int32_t UpdateSurface(const std::any& surface) = 0;
    virtual int32_t SetMaxVideoFrameRate(int32_t frameRate) = 0;
    virtual int32_t AcquireAudioBuffer(std::shared_ptr<AudioBuffer> &audioBuffer, AudioCaptureSourceType type) = 0;
    virtual sptr<OHOS::SurfaceBuffer> AcquireVideoBuffer(int32_t &fence, int64_t &timestamp, OHOS::Rect &damage) = 0;
    virtual int32_t ReleaseAudioBuffer(AudioCaptureSourceType type) = 0;
    virtual int32_t ReleaseVideoBuffer() = 0;
    virtual int32_t ExcludeWindowContent(int32_t *windowIDs, int32_t windowCount) = 0;
    virtual int32_t ExcludeAudioContent(AVScreenCaptureFilterableAudioContent audioType) = 0;
    virtual bool IsErrorCallBackEnabled()
    {
        return false;
    }
    virtual bool IsDataCallBackEnabled()
    {
        return false;
    }
    virtual bool IsStateChangeCallBackEnabled()
    {
        return false;
    }
};

class __attribute__((visibility("default"))) ScreenCaptureMockFactory {
public:
    static std::shared_ptr<ScreenCaptureMock> CreateScreenCapture();
private:
    ScreenCaptureMockFactory() = delete;
    ~ScreenCaptureMockFactory() = delete;
};
} // namespace Media
} // namespace OHOS
#endif
 
HWTEST_F(ScreenCaptureServerFunctionTest, UpdateSurface_001, TestSize.Level2)
{
    screenCaptureServer_->captureState_ = AVScreenCaptureState::CREATED;
    int ret = screenCaptureServer_->UpdateSurface(nullptr);
    ASSERT_EQ(ret, MSERR_INVALID_OPERATION);
}
 
HWTEST_F(ScreenCaptureServerFunctionTest, UpdateSurface_002, TestSize.Level2)
{
    screenCaptureServer_->captureState_ = AVScreenCaptureState::CREATED;
    screenCaptureServer_->isSurfaceMode_ = true;
    int ret = screenCaptureServer_->UpdateSurface(nullptr);
    ASSERT_EQ(ret, MSERR_INVALID_OPERATION);
}
 
HWTEST_F(ScreenCaptureServerFunctionTest, UpdateSurface_003, TestSize.Level2)
{
    screenCaptureServer_->captureState_ = AVScreenCaptureState::STARTED;
    screenCaptureServer_->isSurfaceMode_ = true;
    int ret = screenCaptureServer_->UpdateSurface(nullptr);
    ASSERT_EQ(ret, MSERR_INVALID_OPERATION);
}
 
/**
 * @tc.name: screen_capture_with_surface_update_surface
 * @tc.desc: do screencapture
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(ScreenCaptureUnitTest, screen_capture_with_surface_update_surface, TestSize.Level2)
{
    MEDIA_LOGI("ScreenCaptureUnitTest screen_capture_with_surface_update_surface before");
    SetConfig(config_);
    config_.videoInfo.videoCapInfo.videoFrameWidth = 720;
    config_.videoInfo.videoCapInfo.videoFrameHeight = 1280;
    config_.videoInfo.videoCapInfo.videoSource = VIDEO_SOURCE_SURFACE_RGBA;
    bool isMicrophone = false;
    screenCapture_->SetMicrophoneEnabled(isMicrophone);
    EXPECT_EQ(MSERR_OK, screenCapture_->Init(config_));
 
    sptr<OHOS::Surface> consumer = OHOS::Surface::CreateSurfaceAsConsumer();
    consumer->SetDefaultUsage(BUFFER_USAGE_CPU_READ | BUFFER_USAGE_MEM_MMZ_CACHE);
    auto producer = consumer->GetProducer();
    auto producerSurface = OHOS::Surface::CreateSurfaceAsProducer(producer);
 
    sptr<IBufferConsumerListener> surfaceCb = OHOS::sptr<ScreenCapBufferDemoConsumerListener>::MakeSptr(consumer);
    consumer->RegisterConsumerListener(surfaceCb);
 
    EXPECT_EQ(MSERR_OK, screenCapture_->StartScreenCaptureWithSurface(producerSurface));
    sleep(RECORDER_TIME);
    cout << "screenCapture_->UpdateSurface start 1" << endl;
    EXPECT_EQ(MSERR_OK, screenCapture_->UpdateSurface(producerSurface));
    cout << "screenCapture_->UpdateSurface end 1" << endl;
    sleep(RECORDER_TIME);
    EXPECT_EQ(MSERR_OK, screenCapture_->StopScreenCapture());
    EXPECT_EQ(MSERR_OK, screenCapture_->Release());
    CloseFile();
    MEDIA_LOGI("ScreenCaptureUnitTest screen_capture_with_surface_update_surface after");
}