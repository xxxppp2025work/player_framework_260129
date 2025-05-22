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

#include <algorithm>
#include "media_errors.h"
#include "sound_parser_unittest.h"
#include "avsource_impl.h"
#include "parallel_stream_manager.h"
#include "avsharedmemorybase.h"
#include "soundpool_mock.h"

namespace OHOS {
namespace Media {
using namespace std;
using namespace testing;
using namespace testing::ext;

void SoundParserUnitTest::SetUpTestCase(void)
{
}

void SoundParserUnitTest::TearDownTestCase(void)
{
}

void SoundParserUnitTest::SetUp(void)
{
    soundParser_ = std::make_shared<SoundParser>(1, "testurl");
}

void SoundParserUnitTest::TearDown(void)
{
    soundParser_ = nullptr;
}

// @tc.name     Test DoParser API
// @tc.number   SoundParser_DoParser_001
// @tc.desc     Test DoParser interface, 4.
HWTEST_F(SoundParserUnitTest, SoundParser_DoParser_001, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t ret;
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    std::shared_ptr<AVDemuxerImpl> demuxer = std::make_shared<AVDemuxerImpl>();
    demuxer->Init(soundParser_->source_);
    soundParser_->demuxer_ = demuxer;
    ret = soundParser_->DoParser();
    EXPECT_NE(soundParser_->source_, nullptr);
    EXPECT_NE(soundParser_->demuxer_, nullptr);
    EXPECT_EQ(soundParser_->callback_, nullptr);
    EXPECT_NE(ret, 0);
}

// @tc.name     Test DoParser API
// @tc.number   SoundParser_DoParser_002
// @tc.desc     Test DoParser interface, 2.
HWTEST_F(SoundParserUnitTest, SoundParser_DoParser_002, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t ret;
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    std::shared_ptr<AVDemuxerImpl> demuxer = std::make_shared<AVDemuxerImpl>();
    demuxer->Init(soundParser_->source_);
    soundParser_->demuxer_ = demuxer;
    std::weak_ptr<ParallelStreamManager> parallelStreamManager;
    soundParser_->callback_ = std::make_shared<ParallelStreamManager::StreamCallBack>(parallelStreamManager);
    ret = soundParser_->DoParser();
    EXPECT_NE(soundParser_->source_, nullptr);
    EXPECT_NE(soundParser_->demuxer_, nullptr);
    EXPECT_NE(soundParser_->callback_, nullptr);
    EXPECT_NE(ret, 0);
}

// @tc.name     Test DoDemuxer API
// @tc.number   SoundParser_DoDemuxer_001
// @tc.desc     Test DoDemuxer interface, 2.
HWTEST_F(SoundParserUnitTest, SoundParser_DoDemuxer_001, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t ret;
    MediaAVCodec::Format trackFormat;
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    std::shared_ptr<AVDemuxerImpl> demuxer = std::make_shared<AVDemuxerImpl>();
    demuxer->Init(soundParser_->source_);
    soundParser_->demuxer_ = demuxer;
    MediaAVCodec::Format sourceFormat;
    int32_t ret2 = soundParser_->source_->GetSourceFormat(sourceFormat);
    ret = soundParser_->DoDemuxer(&trackFormat);
    EXPECT_NE(soundParser_->source_, nullptr);
    EXPECT_NE(soundParser_->demuxer_, nullptr);
    EXPECT_EQ(soundParser_->callback_, nullptr);
    EXPECT_EQ(ret, 0);
    EXPECT_NE(ret2, 0);
}

// @tc.name     Test OnError API
// @tc.number   SoundParser_OnError_001
// @tc.desc     Test OnError interface, 4.
HWTEST_F(SoundParserUnitTest, SoundParser_OnError_001, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec;
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer;
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    SoundDecoderCallback_->isRawFile_ = true;
    AVCodecErrorType errorType = AVCodecErrorType::AVCODEC_ERROR_INTERNAL;
    int32_t errorCode = -1;
    SoundDecoderCallback_->OnError(errorType, errorCode);
    EXPECT_EQ(SoundDecoderCallback_->isRawFile_, true);
}

// @tc.name     Test OnInputBufferAvailable API
// @tc.number   SoundParser_OnInputBufferAvailable_001
// @tc.desc     Test OnInputBufferAvailable interface, 2.
HWTEST_F(SoundParserUnitTest, SoundParser_OnInputBufferAvailable_001, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec;
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer;
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    uint32_t index = 1;
    std::shared_ptr<AVSharedMemory> buffer;
    SoundDecoderCallback_->OnInputBufferAvailable(index, buffer);
    EXPECT_EQ(SoundDecoderCallback_->demuxer_, nullptr);
    sleep(1);
}

// @tc.name     Test OnInputBufferAvailable API
// @tc.number   SoundParser_OnInputBufferAvailable_002
// @tc.desc     Test  OnInputBufferAvailable, 2.
HWTEST_F(SoundParserUnitTest, SoundParser_OnInputBufferAvailable_002, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec = std::make_shared<MyAVCodecAudioDecoder>();
    std::shared_ptr<AVDemuxerImpl> demuxer_value = std::make_shared<AVDemuxerImpl>();
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    demuxer_value->Init(soundParser_->source_);
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer = demuxer_value;
    ASSERT_NE(demuxer, nullptr);
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);
    SoundDecoderCallback_->isRawFile_ = true;
    SoundDecoderCallback_->decodeShouldCompleted_ = false;
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    uint32_t index = 1;
    std::shared_ptr<AVSharedMemory> buffer = std::make_shared<AVSharedMemoryBase>(1, 1, "test");
    SoundDecoderCallback_->amutex_.unlock();
    SoundDecoderCallback_->OnInputBufferAvailable(index, buffer);
    EXPECT_NE(SoundDecoderCallback_->demuxer_, nullptr);
}

// @tc.name     Test OnInputBufferAvailable API
// @tc.number   SoundParser_OnInputBufferAvailable_003
// @tc.desc     Test OnInputBufferAvailable, 1.
HWTEST_F(SoundParserUnitTest, SoundParser_OnInputBufferAvailable_003, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec = std::make_shared<MyAVCodecAudioDecoder>();
    std::shared_ptr<AVDemuxerImpl> demuxer_value = std::make_shared<AVDemuxerImpl>();
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    demuxer_value->Init(soundParser_->source_);
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer = demuxer_value;
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);
    SoundDecoderCallback_->eosFlag_ = false;
    SoundDecoderCallback_->decodeShouldCompleted_ = false;
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    uint32_t index = 1;
    std::shared_ptr<AVSharedMemory> buffer = std::make_shared<AVSharedMemoryBase>(1, 1, "test");
    SoundDecoderCallback_->OnInputBufferAvailable(index, buffer);
    EXPECT_NE(SoundDecoderCallback_->demuxer_, nullptr);
}

// @tc.name     Test DealBufferRawFile API
// @tc.number   SoundParser_DealBufferRawFile_001
// @tc.desc     Test DealBufferRawFile, 2.
HWTEST_F(SoundParserUnitTest, SoundParser_DealBufferRawFile_001, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec = std::make_shared<MyAVCodecAudioDecoder>();
    std::shared_ptr<AVDemuxerImpl> demuxer_value = std::make_shared<AVDemuxerImpl>();
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    demuxer_value->Init(soundParser_->source_);
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer = demuxer_value;
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);
    SoundDecoderCallback_->eosFlag_ = false;
    SoundDecoderCallback_->decodeShouldCompleted_ = false;
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    uint32_t index = 1;
    MediaAVCodec::AVCodecBufferFlag bufferFlag = AVCODEC_BUFFER_FLAG_NONE;
    MediaAVCodec::AVCodecBufferInfo sampleInfo;
    std::shared_ptr<AVSharedMemory> buffer = nullptr;
    SoundDecoderCallback_->DealBufferRawFile(bufferFlag, sampleInfo, index, buffer);
    EXPECT_NE(SoundDecoderCallback_->demuxer_, nullptr);
}

// @tc.name     Test DealBufferRawFile API
// @tc.number   SoundParser_DealBufferRawFile_002
// @tc.desc     Test DealBufferRawFile, 8.
HWTEST_F(SoundParserUnitTest, SoundParser_DealBufferRawFile_002, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec = std::make_shared<MyAVCodecAudioDecoder>();
    std::shared_ptr<AVDemuxerImpl> demuxer_value = std::make_shared<AVDemuxerImpl>();
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    demuxer_value->Init(soundParser_->source_);
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer = demuxer_value;
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);
    SoundDecoderCallback_->decodeShouldCompleted_ = false;
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    uint32_t index = 1;
    MediaAVCodec::AVCodecBufferFlag bufferFlag = AVCODEC_BUFFER_FLAG_EOS;
    MediaAVCodec::AVCodecBufferInfo sampleInfo;
    std::shared_ptr<AVSharedMemory> buffer = nullptr;
    std::shared_ptr<MockSoundDecodeListener> testvalue = std::make_shared<MockSoundDecodeListener>();
    SoundDecoderCallback_->listener_ = testvalue;
    std::shared_ptr<SoundPoolMock> soundPool = std::make_shared<SoundPoolMock>();
    SoundDecoderCallback_->callback_ = std::make_shared<SoundPoolCallbackTest>(soundPool);
    
    auto mockAVDemuxerImpl = std::make_shared<MockAVDemuxerImpl>();
    EXPECT_NE(mockAVDemuxerImpl, nullptr);
    EXPECT_CALL(*mockAVDemuxerImpl, ReadSample(_,_,_,_)).WillRepeatedly(Return(AVCS_ERR_OK));

    SoundDecoderCallback_->DealBufferRawFile(bufferFlag, sampleInfo, index, buffer);
    EXPECT_NE(SoundDecoderCallback_->demuxer_, nullptr);
}

// @tc.name     Test DealBufferRawFile API
// @tc.number   SoundParser_DealBufferRawFile_003
// @tc.desc     Test DealBufferRawFile, 1.
HWTEST_F(SoundParserUnitTest, SoundParser_DealBufferRawFile_003, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec = std::make_shared<MyAVCodecAudioDecoder>();
    std::shared_ptr<AVDemuxerImpl> demuxer_value = std::make_shared<AVDemuxerImpl>();
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    demuxer_value->Init(soundParser_->source_);
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer = demuxer_value;
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);
    SoundDecoderCallback_->decodeShouldCompleted_ = true;
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    uint32_t index = 1;
    MediaAVCodec::AVCodecBufferFlag bufferFlag = AVCODEC_BUFFER_FLAG_EOS;
    MediaAVCodec::AVCodecBufferInfo sampleInfo;
    sampleInfo.size = 1;
    std::shared_ptr<AVSharedMemory> buffer = nullptr;
    
    auto mockAVDemuxerImpl = std::make_shared<MockAVDemuxerImpl>();
    EXPECT_NE(mockAVDemuxerImpl, nullptr);
    EXPECT_CALL(*mockAVDemuxerImpl, ReadSample(_,_,_,_)).WillRepeatedly(Return(AVCS_ERR_OK));

    SoundDecoderCallback_->DealBufferRawFile(bufferFlag, sampleInfo, index, buffer);
    EXPECT_NE(SoundDecoderCallback_->demuxer_, nullptr);
}

// @tc.name     Test OnOutputBufferAvailable API
// @tc.number   SoundParser_OnOutputBufferAvailable_001
// @tc.desc     Test OnOutputBufferAvailable, 1.
HWTEST_F(SoundParserUnitTest, SoundParser_OnOutputBufferAvailable_001, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec;
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer;
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    MediaAVCodec::AVCodecBufferInfo info;
    MediaAVCodec::AVCodecBufferFlag flag = AVCODEC_BUFFER_FLAG_EOS;
    uint32_t index = 1;
    std::shared_ptr<AVSharedMemory> buffer = std::make_shared<AVSharedMemoryBase>(1, 1, "test");
    SoundDecoderCallback_->OnOutputBufferAvailable(index, info, flag, buffer);
    EXPECT_EQ(SoundDecoderCallback_->demuxer_, nullptr);
}

// @tc.name     Test OnOutputBufferAvailable API
// @tc.number   SoundParser_OnOutputBufferAvailable_002
// @tc.desc     Test OnOutputBufferAvailable, 1.
HWTEST_F(SoundParserUnitTest, SoundParser_OnOutputBufferAvailable_002, TestSize.Level0)
{
    ASSERT_NE(soundParser_, nullptr);
    int32_t soundID = 1;
    std::shared_ptr<MediaAVCodec::AVCodecAudioDecoder> audioDec = std::make_shared<MyAVCodecAudioDecoder>();
    std::shared_ptr<AVDemuxerImpl> demuxer_value = std::make_shared<AVDemuxerImpl>();
    soundParser_->source_ = std::make_shared<MediaAVCodec::AVSourceImpl>();
    demuxer_value->Init(soundParser_->source_);
    std::shared_ptr<MediaAVCodec::AVDemuxer> demuxer = demuxer_value;
    bool isRawFile = true;
    SoundDecoderCallback_ = std::make_shared<SoundDecoderCallback>(soundID, audioDec, demuxer, isRawFile);

    SoundDecoderCallback_->isRawFile_ = true;
    ASSERT_NE(SoundDecoderCallback_, nullptr);
    MediaAVCodec::AVCodecBufferInfo info;
    MediaAVCodec::AVCodecBufferFlag flag = AVCODEC_BUFFER_FLAG_EOS;
    uint32_t index = 1;
    std::shared_ptr<AVSharedMemory> buffer = std::make_shared<AVSharedMemoryBase>(1, 1, "test");
    SoundDecoderCallback_->OnOutputBufferAvailable(index, info, flag, buffer);
    EXPECT_NE(SoundDecoderCallback_->demuxer_, nullptr);
}
} // namespace Media
} // namespace OHOS
