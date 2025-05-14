/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "soundpool_unittest.h"
#include "media_errors.h"
#include "soundpool_manager_multi.h"

using namespace OHOS;
using namespace OHOS::Media;
using namespace testing;
using namespace testing::ext;
using namespace std;

namespace OHOS {
namespace Media {
static const int32_t ID_TEST = 10;
static const int32_t LENGTH_TEST = 10;
static const int32_t SOUNDPOOL_INSTANCE_MAX_NUM = 128;
void SoundPoolUnittest::SetUpTestCase(void)
{}

void SoundPoolUnittest::TearDownTestCase(void)
{}

void SoundPoolUnittest::SetUp(void)
{
    soundPool_ = std::make_shared<SoundPool>();
}

void SoundPoolUnittest::TearDown(void)
{
}

/**
 * @tc.name  : Test CheckInitParam
 * @tc.number: CheckInitParam_001
 * @tc.desc  : Test Return false, 1.
 */
HWTEST_F(SoundPoolUnittest, CheckInitParam_001, TestSize.Level0)
{
    ASSERT_NE(soundPool_, nullptr);
    int maxStreams = 1;
    AudioStandard::AudioRendererInfo audioRenderInfo;
    audioRenderInfo.rendererFlags = -1;
    auto ret = SoundPool::CheckInitParam(maxStreams, audioRenderInfo);
    EXPECT_EQ(ret, false);
}

/**
 * @tc.name  : Test Play
 * @tc.number: Play_001
 * @tc.desc  : Test return -1, 1.
 */
HWTEST_F(SoundPoolUnittest, Play_001, TestSize.Level0)
{
    ASSERT_NE(soundPool_, nullptr);
    std::shared_ptr<MockSoundParser> mockPtr = std::make_shared<MockSoundParser>(1, "mock");
    EXPECT_CALL(*mockPtr, IsSoundParserCompleted()).WillRepeatedly(Return(false));
    std::shared_ptr<SoundParser> testPtr = mockPtr;
    auto soundIDManager = std::make_shared<MockSoundIDManager>();
    EXPECT_CALL(*soundIDManager, FindSoundParser(_)).WillRepeatedly(Return(testPtr));
    soundPool_->soundIDManager_ = soundIDManager;
    int32_t soundID = 0;
    PlayParams playParameters;
    auto ret = soundPool_->Play(soundID, playParameters);
    EXPECT_EQ(ret, -1);
}

/**
 * @tc.name  : Test SetPriority
 * @tc.number: SetPriority_001
 * @tc.desc  : Test return MSERR_INVALID_OPERATION, 2.
 */
HWTEST_F(SoundPoolUnittest, SetPriority_001, TestSize.Level0)
{
    ASSERT_NE(soundPool_, nullptr);
    int32_t streamID = 0;
    int32_t priority = 1;
    soundPool_->parallelStreamFlag_ = true;
    int32_t maxStreams = 1;
    AudioStandard::AudioRendererInfo audioRenderInfo;

    auto parllelStreamManager = std::make_shared<MockParallelStreamManager>(maxStreams, audioRenderInfo);
    EXPECT_CALL(*parllelStreamManager, FindStreamLock(_)).WillRepeatedly(Return(nullptr));
    soundPool_->parallelStreamManager_ = parllelStreamManager;

    auto ret = soundPool_->SetPriority(streamID, priority);
    EXPECT_NE(ret, 0);
}

/**
 * @tc.name  : Test SetRate
 * @tc.number: SetRate_001
 * @tc.desc  : Test return MSERR_INVALID_OPERATION, 2.
 */
HWTEST_F(SoundPoolUnittest, SetRate_001, TestSize.Level0)
{
    ASSERT_NE(soundPool_, nullptr);
    int32_t streamID = 0;
    soundPool_->parallelStreamFlag_ = true;
    int32_t maxStreams = 1;
    AudioStandard::AudioRendererInfo audioRenderInfo;
    AudioStandard::AudioRendererRate renderRate = AudioStandard::AudioRendererRate::RENDER_RATE_NORMAL;

    auto parllelStreamManager = std::make_shared<MockParallelStreamManager>(maxStreams, audioRenderInfo);
    EXPECT_CALL(*parllelStreamManager, FindStreamLock(_)).WillRepeatedly(Return(nullptr));
    soundPool_->parallelStreamManager_ = parllelStreamManager;

    auto ret = soundPool_->SetRate(streamID, renderRate);
    EXPECT_NE(ret, 0);
}

/**
 * @tc.name  : Test ReleaseInner
 * @tc.number: ReleaseInner_001
 * @tc.desc  : Test return MSERR_OK, 2.
 */
HWTEST_F(SoundPoolUnittest, ReleaseInner_001, TestSize.Level0)
{
    ASSERT_NE(soundPool_, nullptr);
    soundPool_->apiVersion_ = 1;
    soundPool_->parallelStreamFlag_ = false;
    auto ret = soundPool_->ReleaseInner();
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test SetSoundPoolFrameWriteCallback
 * @tc.number: SetSoundPoolFrameWriteCallback_001
 * @tc.desc  : Test return MSERR_OK, 1.
 */
HWTEST_F(SoundPoolUnittest, SetSoundPoolFrameWriteCallback_001, TestSize.Level0)
{
    ASSERT_NE(soundPool_, nullptr);
    AudioStandard::AudioRendererInfo audioRenderInfo;
    std::shared_ptr<ISoundPoolFrameWriteCallback> frameWriteCallback;

    auto parllelStreamManager = std::make_shared<MockParallelStreamManager>(1, audioRenderInfo);
    EXPECT_CALL(*parllelStreamManager, SetFrameWriteCallback(_)).WillRepeatedly(Return(0));
    soundPool_->parallelStreamManager_ = parllelStreamManager;

    auto ret = soundPool_->SetSoundPoolFrameWriteCallback(frameWriteCallback);
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test GetSoundPoolInstance
 * @tc.number: GetSoundPoolInstance_001
 * @tc.desc  : Test return MSERR_INVALID_OPERATION, 1.
 */
HWTEST_F(SoundPoolUnittest, GetSoundPoolInstance_001, TestSize.Level0)
{
    auto soundPoolManagerMulti = std::make_shared<SoundPoolManagerMulti>();
    ASSERT_NE(soundPoolManagerMulti, nullptr);
    std::shared_ptr<SoundPool> soundPool;
    for (int i = 0; i < (SOUNDPOOL_INSTANCE_MAX_NUM + 1); ++i) {
        soundPoolManagerMulti->soundPools_.push_back(soundPool);
    }
    auto ret = soundPoolManagerMulti->GetSoundPoolInstance(soundPool);
    EXPECT_NE(ret, 0);
}
}  // namespace Media
}  // namespace OHOS
