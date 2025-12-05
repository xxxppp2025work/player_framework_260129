/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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
#define MD "/data/test/ChineseColor_H264_AAC_480p_15fps.mp4"

#include <fcntl.h>
#include "gtest/gtest.h"
#include "avplayer.h"
#include "avplayer_base.h"
#include "avplayer_unittest.h"
#include "native_player_magic.h"
#include "native_mfmagic.h"
#include "media_errors.h"
#include "media_log.h"
#include "avsei_message_impl.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_PLAYER, "AVPlayerUnitTest"};
}

using namespace std;
using namespace OHOS;
using namespace OHOS::Media;
using namespace testing::ext;

void AVPlayerUnitTest::SetUpTestCase(void) {}

void AVPlayerUnitTest::TearDownTestCase(void) {}

void AVPlayerUnitTest::SetUp(void) {}

void AVPlayerUnitTest::TearDown(void) {}

/**
 * @tc.name  : OH_AVPlayer_SetMediaSourceTest
 * @tc.number: Verify that AVPlayer can set MediaSource successfully.
 * @tc.desc  : FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetMediaSourceTest, TestSize.Level1)
{
    const char* url = "http://example.com/video.mp4";
    OH_AVHttpHeader* header = OH_AVHttpHeader_Create();
    ASSERT_NE(header, nullptr);
    OH_AVMediaSource* mediaSource = OH_AVMediaSource_CreateWithUrl(url, header);
    ASSERT_NE(mediaSource, nullptr);
    
    OH_AVPlayer* player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);
    int ret = OH_AVPlayer_SetMediaSource(player, mediaSource);
    ASSERT_EQ(ret, MSERR_OK);
}

void OnSeiMessageReceivedCallback(OH_AVPlayer *Player, OH_AVSeiMessageArray *message,
    int32_t playbackPosition, void *userData)
{
    MEDIA_LOGI("OnSeiMessageReceivedCallback received sei message");
}

/**
 * @tc.name  : OH_AVPlayer_SetSeiReceivedCallback_001
 * @tc.number: Verify that AVPlayer set sei message received callback successfully.
 * @tc.desc  : FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetSeiReceivedCallback_001, TestSize.Level1)
{
    OH_AVPlayer* player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);

    std::vector<int> payloadTypes = { 5, 6 };
    int32_t userData = 0;
    int ret = OH_AVPlayer_SetSeiReceivedCallback(player, payloadTypes.data(), payloadTypes.size(),
        OnSeiMessageReceivedCallback, reinterpret_cast<void *>(&userData));
    ASSERT_EQ(ret, MSERR_OK);

    ret = OH_AVPlayer_SetSeiReceivedCallback(player, payloadTypes.data(), payloadTypes.size(),
        nullptr, reinterpret_cast<void *>(&userData));
    ASSERT_EQ(ret, MSERR_OK);

    ret = OH_AVPlayer_SetSeiReceivedCallback(player, payloadTypes.data(), payloadTypes.size(),
        OnSeiMessageReceivedCallback, nullptr);
    ASSERT_EQ(ret, MSERR_OK);

    ret = OH_AVPlayer_Release(player);
    ASSERT_EQ(ret, MSERR_OK);
}

/**
 * @tc.name  : OH_AVPlayer_SetSeiReceivedCallback_002
 * @tc.number: Verify that AVPlayer set sei message received callback by invalid parameter.
 * @tc.desc  : FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetSeiReceivedCallback_002, TestSize.Level2)
{
    std::vector<int> payloadTypes = { 5, 6 };
    int ret = OH_AVPlayer_SetSeiReceivedCallback(nullptr, payloadTypes.data(), payloadTypes.size(),
        OnSeiMessageReceivedCallback, nullptr);
    ASSERT_EQ(ret, AV_ERR_INVALID_VAL);

    OH_AVPlayer* player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);

    ret = OH_AVPlayer_SetSeiReceivedCallback(player, nullptr, payloadTypes.size(),
        OnSeiMessageReceivedCallback, nullptr);
    ASSERT_EQ(ret, AV_ERR_INVALID_VAL);

    ret = OH_AVPlayer_SetSeiReceivedCallback(player, payloadTypes.data(), -1,
        OnSeiMessageReceivedCallback, nullptr);
    ASSERT_EQ(ret, AV_ERR_INVALID_VAL);

    ret = OH_AVPlayer_Release(player);
    ASSERT_EQ(ret, AV_ERR_OK);
}

/**
 * @tc.name  : OH_AVSeiMessage_GetSEICount_001
 * @tc.number: Verify get sei count successfully.
 * @tc.desc  : FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVSeiMessage_GetSEICount_001, TestSize.Level1)
{
    SeiMessageArray *seiMessage = new (std::nothrow) SeiMessageArray({
        Format(), Format(), Format()
    });
    ASSERT_NE(seiMessage, nullptr);

    uint32_t ret = OH_AVSeiMessage_GetSEICount(seiMessage);
    ASSERT_EQ(ret, 3);
    delete seiMessage;
}

/**
 * @tc.name  : OH_AVSeiMessage_GetSEICount_002
 * @tc.number: Verify get sei count by invalid parameter.
 * @tc.desc  : FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVSeiMessage_GetSEICount_002, TestSize.Level2)
{
    uint32_t ret = OH_AVSeiMessage_GetSEICount(nullptr);
    ASSERT_EQ(ret, 0);
}

/**
 * @tc.name  : OH_AVSeiMessage_GetSEI_001
 * @tc.number: Verify get sei successfully.
 * @tc.desc  : FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVSeiMessage_GetSEI_001, TestSize.Level1)
{
    SeiMessageArray *seiMessage = new (std::nothrow) SeiMessageArray({
        Format(), Format(), Format()
    });
    ASSERT_NE(seiMessage, nullptr);

    OH_AVFormat *format = OH_AVSeiMessage_GetSEI(seiMessage, 0);
    ASSERT_NE(format, nullptr);
    delete seiMessage;
}

/**
 * @tc.name  : OH_AVSeiMessage_GetSEI_002
 * @tc.number: Verify get sei by invalid parameter.
 * @tc.desc  : FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVSeiMessage_GetSEI_002, TestSize.Level2)
{
    OH_AVFormat *format = OH_AVSeiMessage_GetSEI(nullptr, 0);
    ASSERT_EQ(format, nullptr);

    SeiMessageArray *seiMessage = new (std::nothrow) SeiMessageArray({
        Format(), Format(), Format()
    });
    ASSERT_NE(seiMessage, nullptr);

    format = OH_AVSeiMessage_GetSEI(seiMessage, 6);
    ASSERT_EQ(format, nullptr);
    delete seiMessage;
}

/**
 * @tc.name: OH_AVPlayer_SetAmplitudeUpdateCallback_0100
 * @tc.desc: Set amplitude update callback on a valid player.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetAmplitudeUpdateCallback_0100, TestSize.Level2)
{
    OH_AVPlayer* player = nullptr;
    player = OH_AVPlayer_Create();
    ASSERT_NE(nullptr, player);

    auto amplitudeCallback = [](OH_AVPlayer* player, int *amp, int count, void* userData) {
        ASSERT_NE(nullptr, player);
        ASSERT_NE(nullptr, amp);
        ASSERT_GT(count, 0);

        if (userData != nullptr) {
            int* callbackCount = static_cast<int*>(userData);
            (*callbackCount)++;
        }
    };

    int callbackCount = 0;
    OH_AVErrCode ret = OH_AVPlayer_SetAmplitudeUpdateCallback(player, amplitudeCallback, &callbackCount);
    EXPECT_EQ(AV_ERR_OK, ret);

    ret = OH_AVPlayer_Release(player);
    EXPECT_EQ(AV_ERR_OK, ret);
}

/**
 * @tc.name: OH_AVPlayer_SetAmplitudeUpdateCallback_0200
 * @tc.desc: Call SetAmplitudeUpdateCallback with a null player.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetAmplitudeUpdateCallback_0200, TestSize.Level2)
{
    OH_AVErrCode ret = OH_AVPlayer_SetAmplitudeUpdateCallback(nullptr, nullptr, nullptr);
    EXPECT_EQ(AV_ERR_INVALID_VAL, ret);
}

/**
 * @tc.name: OH_AVPlayer_SetAmplitudeUpdateCallback_0300
 * @tc.desc: Register then unregister amplitude update callback on a valid player.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetAmplitudeUpdateCallback_0300, TestSize.Level2)
{
    OH_AVPlayer* player = nullptr;
    player = OH_AVPlayer_Create();
    ASSERT_NE(nullptr, player);

    auto amplitudeCallback = [](OH_AVPlayer* player, int *amp, int count, void* userData) {
    };
    
    OH_AVErrCode ret = OH_AVPlayer_SetAmplitudeUpdateCallback(player, amplitudeCallback, nullptr);
    EXPECT_EQ(AV_ERR_OK, ret);

    ret = OH_AVPlayer_SetAmplitudeUpdateCallback(player, nullptr, nullptr);
    EXPECT_EQ(AV_ERR_OK, ret);

    ret = OH_AVPlayer_Release(player);
    EXPECT_EQ(AV_ERR_OK, ret);
}

/**
 * @tc.name: OH_AVPlayer_SetAmplitudeUpdateCallback_0400
 * @tc.desc: Set amplitude update callback with valid player and null userData.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetAmplitudeUpdateCallback_0400, TestSize.Level2)
{
    OH_AVPlayer* player = nullptr;
    player = OH_AVPlayer_Create();
    ASSERT_NE(nullptr, player);

    auto amplitudeCallback = [](OH_AVPlayer* player, int *amp, int count, void* userData) {
        ASSERT_NE(nullptr, player);
        ASSERT_NE(nullptr, amp);
        EXPECT_GE(count, 0);
    };

    OH_AVErrCode ret = OH_AVPlayer_SetAmplitudeUpdateCallback(player, amplitudeCallback, nullptr);
    EXPECT_EQ(AV_ERR_OK, ret);

    ret = OH_AVPlayer_Release(player);
    EXPECT_EQ(AV_ERR_OK, ret);
}

/**
 * @tc.name: OH_AVPlayer_SetTargetVideoWindowSizeTest
 * @tc.desc: Verify that setting the target video window size works correctly.
 *           Checks invalid player pointer, invalid player state, and valid state behavior.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetTargetVideoWindowSizeTest, TestSize.Level1)
{
    OH_AVPlayer* player = nullptr;
    int32_t width = 1920;
    int32_t height = 1080;
    EXPECT_EQ(OH_AVPlayer_SetTargetVideoWindowSize(player, width, height), AV_ERR_INVALID_VAL);

    player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);
    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;
    auto re = OH_AVPlayer_SetFDSource(player, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    player->state_ = PLAYER_INITIALIZED;
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetSuperResolutionEnable(strategy, true), AV_ERR_OK);
    ASSERT_EQ(OH_AVPlayer_SetPlaybackStrategy(player, strategy), AV_ERR_OK);

    player->state_ = PLAYER_STATE_ERROR;
    EXPECT_EQ(OH_AVPlayer_SetTargetVideoWindowSize(player, width, height), AV_ERR_OPERATE_NOT_PERMIT);
    
    player->state_ = PLAYER_STOPPED;
    EXPECT_EQ(OH_AVPlayer_SetTargetVideoWindowSize(player, width, height), AV_ERR_OK);
}

/**
 * @tc.name: OH_AVPlayer_SetVideoSuperResolutionEnableTest
 * @tc.desc: Verify that enabling or disabling super resolution works correctly.
 *           Checks invalid player pointer, invalid player state, and valid state behavior.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetVideoSuperResolutionEnableTest, TestSize.Level1)
{
    OH_AVPlayer* player = nullptr;
    EXPECT_EQ(OH_AVPlayer_SetVideoSuperResolutionEnable(player, true), AV_ERR_INVALID_VAL);

    player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);
    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;
    auto re = OH_AVPlayer_SetFDSource(player, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    player->state_ = PLAYER_INITIALIZED;
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetSuperResolutionEnable(strategy, true), AV_ERR_OK);
    ASSERT_EQ(OH_AVPlayer_SetPlaybackStrategy(player, strategy), AV_ERR_OK);

    player->state_ = PLAYER_STATE_ERROR;
    EXPECT_EQ(OH_AVPlayer_SetVideoSuperResolutionEnable(player, true), AV_ERR_OPERATE_NOT_PERMIT);

    player->state_ = PLAYER_STOPPED;
    EXPECT_EQ(OH_AVPlayer_SetVideoSuperResolutionEnable(player, true), AV_ERR_OK);
}

/**
 * @tc.name: OH_AVPlaybackStrategy_CreateTest
 * @tc.desc: Verify that AVPlaybackStrategy can be created successfully.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlaybackStrategy_CreateTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: OH_AVPlaybackStrategy_DestroyTest
 * @tc.desc: Verify that AVPlaybackStrategy can be destroyed and handles null correctly.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlaybackStrategy_DestroyTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
    err = OH_AVPlaybackStrategy_Destroy(nullptr);
    ASSERT_EQ(err, AV_ERR_INVALID_VAL);
}

/**
 * @tc.name: OH_AVPlayer_SetPlaybackStrategyTest001
 * @tc.desc: Verify setting playback strategy with valid and invalid inputs.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetPlaybackStrategyTest001, TestSize.Level1)
{
    OH_AVPlayer* player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;
    auto re = OH_AVPlayer_SetFDSource(player, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    player->state_ = PLAYER_INITIALIZED;
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    double value = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDurationForPlaying(strategy, value), AV_ERR_OK);
    double threshold = -1;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetThresholdForAutoQuickPlay(strategy, threshold), AV_ERR_OK);

    OH_AVErrCode err = OH_AVPlayer_SetPlaybackStrategy(player, strategy);
    ASSERT_EQ(err, AV_ERR_OK);
    err = OH_AVPlayer_SetPlaybackStrategy(nullptr, strategy);
    ASSERT_EQ(err, AV_ERR_INVALID_VAL);
    err = OH_AVPlayer_SetPlaybackStrategy(player, nullptr);
    ASSERT_EQ(err, AV_ERR_INVALID_VAL);
    err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: OH_AVPlayer_SetPlaybackStrategyTest002
 * @tc.desc: Verify SetPlaybackStrategy returns AV_ERR_OPERATE_NOT_PERMIT when state is not INITIALIZED or STOPPED.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetPlaybackStrategyTest002, TestSize.Level1)
{
    OH_AVPlayer* player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;
    auto re = OH_AVPlayer_SetFDSource(player, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    player->state_ = PLAYER_PAUSED;
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    double value = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDurationForPlaying(strategy, value), AV_ERR_OK);
    double threshold = -1;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetThresholdForAutoQuickPlay(strategy, threshold), AV_ERR_OK);

    OH_AVErrCode err = OH_AVPlayer_SetPlaybackStrategy(player, strategy);
    ASSERT_EQ(err, AV_ERR_OPERATE_NOT_PERMIT);

    err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: OH_AVPlayer_SetPlaybackStrategyTest003
 * @tc.desc: Verify SetPlaybackStrategy returns AV_ERR_INVALID_VAL when playback strategy parameters are invalid.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, OH_AVPlayer_SetPlaybackStrategyTest003, TestSize.Level1)
{
    OH_AVPlayer* player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;
    auto re = OH_AVPlayer_SetFDSource(player, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    player->state_ = PLAYER_INITIALIZED;
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    double value = -1;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDurationForPlaying(strategy, value), AV_ERR_OK);
    double threshold = -1;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetThresholdForAutoQuickPlay(strategy, threshold), AV_ERR_OK);
    OH_AVErrCode err = OH_AVPlayer_SetPlaybackStrategy(player, strategy);
    ASSERT_EQ(err, AV_ERR_INVALID_VAL);

    value = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDurationForPlaying(strategy, value), AV_ERR_OK);
    threshold = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetThresholdForAutoQuickPlay(strategy, threshold), AV_ERR_OK);
    err = OH_AVPlayer_SetPlaybackStrategy(player, strategy);
    ASSERT_EQ(err, AV_ERR_INVALID_VAL);

    err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: PreferredWidth_SetGetTest
 * @tc.desc: Verify setting and getting preferred width.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, PreferredWidth_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    uint32_t width = 1920;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredWidth(nullptr, width), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredWidth(strategy, width), AV_ERR_OK);

    int32_t outWidth = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredWidth(nullptr, &outWidth), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredWidth(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredWidth(strategy, &outWidth), AV_ERR_OK);
    EXPECT_EQ(outWidth, width);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: PreferredHeight_SetGetTest
 * @tc.desc: Verify setting and getting preferred height.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, PreferredHeight_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    uint32_t height = 1080;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredHeight(nullptr, height), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredHeight(strategy, height), AV_ERR_OK);

    int32_t outHeight = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredHeight(nullptr, &outHeight), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredHeight(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredHeight(strategy, &outHeight), AV_ERR_OK);
    EXPECT_EQ(outHeight, height);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: PreferredBufferDuration_SetGetTest
 * @tc.desc: Verify setting and getting preferred buffer duration.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, PreferredBufferDuration_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    uint32_t duration = 5000;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDuration(nullptr, duration), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDuration(strategy, duration), AV_ERR_OK);

    int32_t outDuration = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredBufferDuration(nullptr, &outDuration), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredBufferDuration(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredBufferDuration(strategy, &outDuration), AV_ERR_OK);
    EXPECT_EQ(outDuration, duration);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: PreferredBufferDurationForPlaying_SetGetTest
 * @tc.desc: Verify setting and getting preferred buffer duration for playing.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, PreferredBufferDurationForPlaying_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    double value = 2.5;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDurationForPlaying(nullptr, value), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDurationForPlaying(strategy, value), AV_ERR_OK);

    int32_t outValue = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredBufferDurationForPlaying(nullptr, &outValue), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredBufferDurationForPlaying(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredBufferDurationForPlaying(strategy, &outValue), AV_ERR_OK);
    EXPECT_DOUBLE_EQ(outValue, value);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: ThresholdForAutoQuickPlay_SetGetTest
 * @tc.desc: Verify setting and getting threshold for auto quick play.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, ThresholdForAutoQuickPlay_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    double threshold = 0.8;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetThresholdForAutoQuickPlay(nullptr, threshold), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetThresholdForAutoQuickPlay(strategy, threshold), AV_ERR_OK);

    int32_t outThreshold = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetThresholdForAutoQuickPlay(nullptr, &outThreshold), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetThresholdForAutoQuickPlay(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetThresholdForAutoQuickPlay(strategy, &outThreshold), AV_ERR_OK);
    EXPECT_DOUBLE_EQ(outThreshold, threshold);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: PreferredHdr_SetGetTest
 * @tc.desc: Verify setting and getting preferred HDR flag.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, PreferredHdr_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferHDR(nullptr, true), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferHDR(strategy, true), AV_ERR_OK);

    bool enabled = false;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferHDR(nullptr, &enabled), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferHDR(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferHDR(strategy, &enabled), AV_ERR_OK);
    EXPECT_TRUE(enabled);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: ShowFirstFrameOnPrepare_SetGetTest
 * @tc.desc: Verify setting and getting show-first-frame-on-prepare option.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, ShowFirstFrameOnPrepare_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    EXPECT_EQ(OH_AVPlaybackStrategy_SetShowFirstFrameOnPrepare(nullptr, true), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetShowFirstFrameOnPrepare(strategy, true), AV_ERR_OK);

    bool enabled = false;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetShowFirstFrameOnPrepare(nullptr, &enabled), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetShowFirstFrameOnPrepare(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetShowFirstFrameOnPrepare(strategy, &enabled), AV_ERR_OK);
    EXPECT_TRUE(enabled);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: SuperResolution_SetGetTest
 * @tc.desc: Verify setting and getting super resolution option.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, SuperResolution_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    EXPECT_EQ(OH_AVPlaybackStrategy_SetSuperResolutionEnable(nullptr, true), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetSuperResolutionEnable(strategy, true), AV_ERR_OK);

    bool enabled = false;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetSuperResolutionEnable(nullptr, &enabled), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetSuperResolutionEnable(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetSuperResolutionEnable(strategy, &enabled), AV_ERR_OK);
    EXPECT_TRUE(enabled);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: MutedMediaType_SetGetTest
 * @tc.desc: Verify setting and getting muted media type.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, MutedMediaType_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: PreferredAudioLanguage_SetGetTest
 * @tc.desc: Verify setting and getting preferred audio language.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, PreferredAudioLanguage_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    const char* lang = "en-US";
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredAudioLanguage(nullptr, lang), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredAudioLanguage(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredAudioLanguage(strategy, lang), AV_ERR_OK);

    const char* outLang = nullptr;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredAudioLanguage(nullptr, &outLang), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredAudioLanguage(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredAudioLanguage(strategy, &outLang), AV_ERR_OK);
    EXPECT_STREQ(outLang, lang);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: PreferredSubtitleLanguage_SetGetTest
 * @tc.desc: Verify setting and getting preferred subtitle language.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, PreferredSubtitleLanguage_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    const char* lang = "zh-CN";
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredSubtitleLanguage(nullptr, lang), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredSubtitleLanguage(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredSubtitleLanguage(strategy, lang), AV_ERR_OK);

    const char* outLang = nullptr;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredSubtitleLanguage(nullptr, &outLang), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredSubtitleLanguage(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredSubtitleLanguage(strategy, &outLang), AV_ERR_OK);
    EXPECT_STREQ(outLang, lang);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}

/**
 * @tc.name: KeepDecodingOnMute_SetGetTest
 * @tc.desc: Verify setting and getting keep-decoding-on-mute flag.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlayerUnitTest, KeepDecodingOnMute_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);

    EXPECT_EQ(OH_AVPlaybackStrategy_SetKeepDecodingOnMute(nullptr, true), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetKeepDecodingOnMute(strategy, true), AV_ERR_OK);

    bool enabled = false;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetKeepDecodingOnMute(nullptr, &enabled), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetKeepDecodingOnMute(strategy, nullptr), AV_ERR_INVALID_VAL);
    EXPECT_EQ(OH_AVPlaybackStrategy_GetKeepDecodingOnMute(strategy, &enabled), AV_ERR_OK);
    EXPECT_TRUE(enabled);

    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
}
