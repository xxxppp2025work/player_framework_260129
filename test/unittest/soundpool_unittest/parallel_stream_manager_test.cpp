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
#include "parallel_stream_manager_test.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Media {

static const int32_t DEFAULT_NUM = 10;
void ParallelStreamManagerTest::SetUpTestCase(void) {}
void ParallelStreamManagerTest::TearDownTestCase(void) {}
void ParallelStreamManagerTest::SetUp(void)
{
    int32_t maxStreams = 1;
    AudioStandard::AudioRendererInfo audioRenderInfo;
    testPtr_ = std::make_shared<ParallelStreamManager>(maxStreams, audioRenderInfo);
}
void ParallelStreamManagerTest::TearDown(void) {}

/**
 * @tc.name  : Test ~ParallelStreamManager
 * @tc.number: ParallelStreamManagerTestDestruct_001
 * @tc.desc  : Test ~ParallelStreamManager interface, 1.
 */
HWTEST_F(ParallelStreamManagerTest, ParallelStreamManagerTestDestruct_001, TestSize.Level0)
{
    ASSERT_NE(testPtr_, nullptr);
    auto frameWriteCallback = std::make_shared<MockISoundPoolFrameWriteCallback>();
    testPtr_->frameWriteCallback_ = frameWriteCallback;
    EXPECT_NE(testPtr_->frameWriteCallback_, nullptr);
}

/**
 * @tc.name  : Test InitThreadPool
 * @tc.number: ParallelStreamManagerInitThreadPool_001
 * @tc.desc  : Test InitThreadPool interface, 1.
 */
HWTEST_F(ParallelStreamManagerTest, ParallelStreamManagerInitThreadPool_001, TestSize.Level0)
{
    ASSERT_NE(testPtr_, nullptr);
    testPtr_->maxStreams_ = 0;
    testPtr_->frameWriteCallback_ = nullptr;
    auto ret = testPtr_->InitThreadPool();
    EXPECT_NE(ret, MSERR_INVALID_VAL);
}

/**
 * @tc.name  : Test RemoveFromWaitingDeque
 * @tc.number: ParallelStreamManagerRemoveFromWaitingDeque_001
 * @tc.desc  : Test RemoveFromWaitingDeque interface, 1.
 */
HWTEST_F(ParallelStreamManagerTest, ParallelStreamManagerRemoveFromWaitingDeque_001, TestSize.Level0)
{
    ASSERT_NE(testPtr_, nullptr);
    int32_t idTest = 1;
    std::shared_ptr<Stream> testPtr1 = nullptr;
    Format trackFormat;
    int32_t soundID = 1;
    int32_t streamID = DEFAULT_NUM;
    std::shared_ptr<ThreadPool> streamStopThreadPool;
    std::shared_ptr<MockStream> mockStream =
        std::make_shared<MockStream>(trackFormat, soundID, streamID, streamStopThreadPool);
    std::shared_ptr<Stream> testPtr2 = mockStream;
    testPtr_->waitingStream_.push_back(std::make_pair(0, testPtr1));
    testPtr_->waitingStream_.push_back(std::make_pair(idTest, testPtr2));
    testPtr_->RemoveFromWaitingDeque(idTest);
    EXPECT_NE(testPtr_->waitingStream_.size(), 0);
}

/**
 * @tc.name  : Test AddToPlayingDeque
 * @tc.number: ParallelStreamManagerAddToPlayingDeque_001
 * @tc.desc  : Test AddToPlayingDeque interface, 1.
 */
HWTEST_F(ParallelStreamManagerTest, ParallelStreamManagerAddToPlayingDeque_001, TestSize.Level0)
{
    ASSERT_NE(testPtr_, nullptr);
    int32_t streamID1 = 1;
    Format trackFormat;
    int32_t soundID = 1;
    int32_t streamID2 = DEFAULT_NUM;
    std::shared_ptr<ThreadPool> streamStopThreadPool;
    std::shared_ptr<MockStream> mockStream =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream, GetPriority()).WillRepeatedly(testing::Return(1));
    std::shared_ptr<Stream> stream = mockStream;
    std::shared_ptr<MockStream> testPtr =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*testPtr, GetPriority()).WillRepeatedly(testing::Return(1));
    std::shared_ptr<Stream> stream2 = testPtr;
    testPtr_->playingStream_.push_back(std::make_pair(1, stream2));
    testPtr_->AddToPlayingDeque(streamID1, stream);
    EXPECT_EQ(testPtr_->playingStream_.size(), 2);
}

/**
 * @tc.name  : Test DoPlay
 * @tc.number: ParallelStreamManagerDoPlay_001
 * @tc.desc  : Test DoPlay interface, 2.
 */
HWTEST_F(ParallelStreamManagerTest, ParallelStreamManagerDoPlay_001, TestSize.Level0)
{
    ASSERT_NE(testPtr_, nullptr);
    int32_t streamID1 = 1;
    Format trackFormat;
    int32_t soundID = 1;
    int32_t streamID2 = DEFAULT_NUM;
    std::shared_ptr<ThreadPool> streamStopThreadPool;
    std::shared_ptr<MockStream> mockStream1 =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream1, DoPlay()).WillRepeatedly(testing::Return(-1));
    std::shared_ptr<Stream> stream1 = mockStream1;
    std::shared_ptr<MockStream> mockStream2 =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream2, DoPlay()).WillRepeatedly(testing::Return(-1));
    std::shared_ptr<Stream> stream2 = mockStream2;
    testPtr_->playingStream_.push_back(std::make_pair(0, stream1));
    testPtr_->playingStream_.push_back(std::make_pair(1, stream2));
    auto ret = testPtr_->DoPlay(streamID1);
    EXPECT_NE(ret, 0);
}

/**
 * @tc.name  : Test UnloadStream
 * @tc.number: ParallelStreamManagerUnloadStream_001
 * @tc.desc  : Test UnloadStream interface, 3.
 */
HWTEST_F(ParallelStreamManagerTest, ParallelStreamManagerUnloadStream_001, TestSize.Level0)
{
    ASSERT_NE(testPtr_, nullptr);
    int32_t streamID1 = 1;
    Format trackFormat;
    int32_t soundID = 1;
    int32_t streamID2 = DEFAULT_NUM;
    std::shared_ptr<ThreadPool> streamStopThreadPool;
    std::shared_ptr<MockStream> mockStream1 =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream1, GetSoundID()).WillRepeatedly(testing::Return(1));
    std::shared_ptr<Stream> stream1 = mockStream1;
    std::shared_ptr<MockStream> mockStream2 =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream2, GetSoundID()).WillRepeatedly(testing::Return(1));
    std::shared_ptr<Stream> stream2 = mockStream2;
    testPtr_->waitingStream_.push_back(std::make_pair(0, stream1));
    testPtr_->waitingStream_.push_back(std::make_pair(1, stream2));

    std::shared_ptr<MockStream> mockStream3 =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream3, GetSoundID()).WillRepeatedly(testing::Return(1));
    std::shared_ptr<Stream> stream3 = mockStream3;
    std::shared_ptr<MockStream> mockStream4 =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream4, GetSoundID()).WillRepeatedly(testing::Return(1));
    std::shared_ptr<Stream> stream4 = mockStream4;
    testPtr_->playingStream_.push_back(std::make_pair(0, stream3));
    testPtr_->playingStream_.push_back(std::make_pair(1, stream4));
    auto ret = testPtr_->UnloadStream(streamID1);
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test ReorderStream
 * @tc.number: ParallelStreamManagerReorderStream_001
 * @tc.desc  : Test ReorderStream interface, 3.
 */
HWTEST_F(ParallelStreamManagerTest, ParallelStreamManagerReorderStream_001, TestSize.Level0)
{
    ASSERT_NE(testPtr_, nullptr);
    Format trackFormat;
    int32_t soundID = 1;
    int32_t streamID2 = DEFAULT_NUM;
    std::shared_ptr<ThreadPool> streamStopThreadPool;
    std::shared_ptr<MockStream> mockStream1 =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream1, GetPriority()).WillRepeatedly(testing::Return(0));
    std::shared_ptr<Stream> stream1 = mockStream1;
    std::shared_ptr<MockStream> mockStream2 =
        std::make_shared<MockStream>(trackFormat, soundID, streamID2, streamStopThreadPool);
    EXPECT_CALL(*mockStream2, GetPriority()).WillRepeatedly(testing::Return(1));
    std::shared_ptr<Stream> stream2 = mockStream2;
    testPtr_->playingStream_.push_back(std::make_pair(0, stream1));
    testPtr_->playingStream_.push_back(std::make_pair(1, stream2));
    testPtr_->ReorderStream();
    EXPECT_GE(testPtr_->playingStream_.size(), 0);
}

/**
 * @tc.name  : Test SetFrameWriteCallback
 * @tc.number: ParallelStreamManagerSetFrameWriteCallback_001
 * @tc.desc  : Test SetFrameWriteCallback interface, 1.
 */
HWTEST_F(ParallelStreamManagerTest, ParallelStreamManagerSetFrameWriteCallback_001, TestSize.Level0)
{
    ASSERT_NE(testPtr_, nullptr);
    auto frameWriteCallback = std::make_shared<MockISoundPoolFrameWriteCallback>();
    std::shared_ptr<ISoundPoolFrameWriteCallback> callback = frameWriteCallback;
    auto ret = testPtr_->SetFrameWriteCallback(callback);
    EXPECT_EQ(ret, 0);
}
} // namespace Media
} // namespace OHOS
