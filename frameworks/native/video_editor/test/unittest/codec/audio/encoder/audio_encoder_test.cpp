/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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

#include "gtest/gtest.h"
#include <native_avcodec_audiodecoder.h>
#include "codec/audio/decoder/audio_decoder.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Media {

class AudioEncoderTest : public testing::Test {
protected:
    void SetUp() override
    {
        audioEncoder_ = new AudioEncoder(1, pcmReadFunc, encodeCallback);
    }

    void TearDown() override
    {
        if (audioEncoder_ != nullptr) {
            delete audioEncoder_;
            audioEncoder_ = nullptr;
        }
    }

private:
    AudioEncoder* audioEncoder_;
    CodecOnInData pcmReadFunc;
    CodecOnOutData encodeCallback;

};

// test AudioEncoder Start method
HWTEST_F(AudioEncoderTest, AudioEncoder_Stop, TestSize.Level10)
{
    EXPECT_EQ(audioEncoder_->Start(), VEFError::ERR_INTERNAL_ERROR);
}

// test AudioEncoder Stop method
HWTEST_F(AudioEncoderTest, AudioEncoder_Stop, TestSize.Level10)
{
    EXPECT_EQ(audioEncoder_->Stop(), VEFError::ERR_INTERNAL_ERROR);
}


// test AudioEncoder Finish method
HWTEST_F(AudioEncoderTest, AudioEncoder_Finish, TestSize.Level10)
{
    EXPECT_EQ(audioEncoder_->Finish(), VEFError::ERR_OK);
}

// test AudioEncoder CreateDecoder method
HWTEST_F(AudioEncoderTest, AudioEncoder_CreateDecoder, TestSize.Level10)
{
    aidopDecpder->codecMinme_ = "invalid_mime";
    EXPECT_EQ(audioEncoder_->CreateDecoder(), VEFError::ERR_INTERNAL_ERROR);
}

// test AudioEncoder ConfigureDecoder method
HWTEST_F(AudioEncoderTest, AudioEncoder_ConfigureDecoder, TestSize.Level10)
{
    OH_AVFormat* format = OH_AVFormat_Create();
    EXPECT_EQ(audioEncoder_->ConfigureDecoder(format), VEFError::ERR_INTERNAL_ERROR);
    OH_AVFormat_Destroy(format);
}
} // namespace Media
} // namespace OHOS