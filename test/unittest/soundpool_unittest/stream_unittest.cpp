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

#include "media_errors.h"
#include "stream_unittest.h"

namespace OHOS {
namespace Media {
using namespace std;
using namespace testing;
using namespace testing::ext;
static const int32_t DEFAULT_NUM = 10;

void SoundPoolStreamUnitTest::SetUpTestCase(void)
{
}

void SoundPoolStreamUnitTest::TearDownTestCase(void)
{
}

void SoundPoolStreamUnitTest::SetUp(void)
{
    Format trackFormat;
    int32_t soundID = 1;
    int32_t streamID = DEFAULT_NUM;
    std::shared_ptr<ThreadPool> streamStopThreadPool;
    stream_ = std::make_shared<Stream>(trackFormat, soundID, streamID, streamStopThreadPool);
}

void SoundPoolStreamUnitTest::TearDown(void)
{
    stream_ = nullptr;
}

// @tc.name     Test GetGlobalId API
// @tc.number   StreamGetGlobalIdUnittest_001
// @tc.desc     Test GetGlobalId interface, 1.
HWTEST_F(SoundPoolStreamUnitTest, StreamGetGlobalIdUnittest_001, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    int32_t soundID = DEFAULT_NUM;
    int32_t ret = 0;
    ret = stream_->GetGlobalId(soundID);
    EXPECT_NE(ret, 0);
}

// @tc.name     Test IsAudioRendererCanMix API
// @tc.number   StreamIsAudioRendererCanMixUnittest_001
// @tc.desc     Test IsAudioRendererCanMix interface, 2.
HWTEST_F(SoundPoolStreamUnitTest, StreamIsAudioRendererCanMixUnittest_001, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    AudioStandard::AudioRendererInfo audioRendererInfo;
    audioRendererInfo.contentType = AudioStandard::ContentType::CONTENT_TYPE_PROMPT;
    bool ret = false;
    ret = stream_->IsAudioRendererCanMix(audioRendererInfo);
    EXPECT_NE(ret, false);
    audioRendererInfo.streamUsage = AudioStandard::StreamUsage::STREAM_USAGE_SYSTEM;
    ret = stream_->IsAudioRendererCanMix(audioRendererInfo);
    EXPECT_EQ(ret, false);
}

// @tc.name     Test OnInterrupt API
// @tc.number   StreamOnInterruptUnittest_001
// @tc.desc     Test OnInterrupt interface, 2.
HWTEST_F(SoundPoolStreamUnitTest, StreamOnInterruptUnittest_001, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    AudioStandard::InterruptEvent interruptEvent;
    interruptEvent.hintType = AudioStandard::InterruptHint::INTERRUPT_HINT_PAUSE;
    stream_->OnInterrupt(interruptEvent);
    EXPECT_NE(interruptEvent.hintType, AudioStandard::InterruptHint::INTERRUPT_HINT_STOP);
}

// @tc.name     Test CheckAndAlignRendererRate API
// @tc.number   StreamCheckAndAlignRendererRateUnittest_001
// @tc.desc     Test CheckAndAlignRendererRate interface, 2.
HWTEST_F(SoundPoolStreamUnitTest, StreamCheckAndAlignRendererRateUnittest_001, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    int32_t rate = DEFAULT_NUM;
    AudioStandard::AudioRendererRate ret = stream_->CheckAndAlignRendererRate(rate);
    EXPECT_EQ(ret, AudioStandard::AudioRendererRate::RENDER_RATE_NORMAL);
}

// @tc.name     Test CreateAudioRenderer API
// @tc.number   StreamCreateAudioRendererUnittest_001
// @tc.desc     Test CreateAudioRenderer interface, 1.
HWTEST_F(SoundPoolStreamUnitTest, StreamCreateAudioRendererUnittest_001, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    AudioStandard::AudioRendererInfo audioRendererInfo;
    PlayParams playParams;
    playParams.cacheDir = "/data/test/cache/dir";
    auto ret = stream_->CreateAudioRenderer(audioRendererInfo, playParams);
    EXPECT_EQ(ret, nullptr);
}

// @tc.name     Test DoPlay API
// @tc.number   StreamDoPlayUnittest_001
// @tc.desc     Test DoPlay interface, 4.
HWTEST_F(SoundPoolStreamUnitTest, StreamDoPlayUnittest_001, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    stream_->audioRenderer_ = std::make_unique<MockAudioRenderer>();
    auto callback = std::make_shared<MockISoundPoolCallback>();
    EXPECT_CALL(*callback, OnError(_)).WillRepeatedly(testing::Return());
    stream_->callback_ = callback;
    auto streamCallback = std::make_shared<MockISoundPoolCallback>();
    EXPECT_CALL(*streamCallback, OnError(_)).WillRepeatedly(testing::Return());
    stream_->streamCallback_ = streamCallback;
    auto ret = stream_->DoPlay();
    stream_->audioRenderer_ = nullptr;
    EXPECT_EQ(ret, MSERR_INVALID_VAL);
}

// @tc.name     Test DoPlay API
// @tc.number   StreamDoPlayUnittest_002
// @tc.desc     Test DoPlay interface, 4.
HWTEST_F(SoundPoolStreamUnitTest, StreamDoPlayUnittest_002, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    stream_->audioRenderer_ = std::make_unique<MockAudioRenderer>();
    auto callback = std::make_shared<MockISoundPoolCallback>();
    EXPECT_CALL(*callback, OnError(_)).WillRepeatedly(testing::Return());
    stream_->callback_ = callback;
    auto streamCallback = std::make_shared<MockISoundPoolCallback>();
    EXPECT_CALL(*streamCallback, OnError(_)).WillRepeatedly(testing::Return());
    EXPECT_CALL(*streamCallback, OnPlayFinished(_)).WillRepeatedly(testing::Return());
    stream_->streamCallback_ = streamCallback;
    auto ret = stream_->DoPlay();
    stream_->audioRenderer_ = nullptr;
    EXPECT_EQ(ret, MSERR_INVALID_VAL);
}

// @tc.name     Test Stop API
// @tc.number   StreamStopUnittest_001
// @tc.desc     Test Stop interface, 1.
HWTEST_F(SoundPoolStreamUnitTest, StreamStopUnittest_001, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    stream_->isRunning_.store(true);
    stream_->audioRenderer_ = std::make_unique<MockAudioRenderer>();
    stream_->callback_ = std::make_shared<MockISoundPoolCallback>();
    auto audioRenderer = std::make_unique<MockAudioRenderer>();
    EXPECT_CALL(*audioRenderer, IsFastRenderer()).WillRepeatedly(testing::Return(true));
    stream_->audioRenderer_ = std::move(audioRenderer);
    auto ret = stream_->Stop();
    EXPECT_EQ(ret, 0);
}

// @tc.name     Test AddStopTask API
// @tc.number   StreamAddStopTaskUnittest_001
// @tc.desc     Test AddStopTask interface, 1.
HWTEST_F(SoundPoolStreamUnitTest, StreamAddStopTaskUnittest_001, TestSize.Level0)
{
    ASSERT_NE(stream_, nullptr);
    stream_->streamCallback_ = nullptr;
    auto audioRenderer = std::make_unique<MockAudioRenderer>();
    EXPECT_CALL(*audioRenderer, IsFastRenderer()).WillRepeatedly(testing::Return(true));
    stream_->audioRenderer_ = std::move(audioRenderer);
    stream_->AddStopTask();
    EXPECT_EQ(stream_->startStopFlag_.load(), true);
}
} // namespace Media
} // namespace OHOS
