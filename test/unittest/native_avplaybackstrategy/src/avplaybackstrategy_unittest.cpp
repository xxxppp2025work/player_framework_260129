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
#include <fcntl.h>
#include "gtest/gtest.h"
#include "avplayer.h"
#include "avplayer_base.h"
#include "avplaybackstrategy_unittest.h"
#include "native_player_magic.h"
#include "native_mfmagic.h"
#include "media_errors.h"

using namespace std;
using namespace OHOS;
using namespace OHOS::Media;
using namespace testing::ext;

void AVPlaybackStrategyUnitTest::SetUpTestCase(void) {}

void AVPlaybackStrategyUnitTest::TearDownTestCase(void) {}

void AVPlaybackStrategyUnitTest::SetUp(void) {}

void AVPlaybackStrategyUnitTest::TearDown(void) {}

/**
 * @tc.name: OH_AVPlaybackStrategy_CreateTest
 * @tc.desc: Verify that AVPlaybackStrategy can be created successfully.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, OH_AVPlaybackStrategy_CreateTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: OH_AVPlaybackStrategy_DestroyTest
 * @tc.desc: Verify that AVPlaybackStrategy can be destroyed and handles null correctly.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, OH_AVPlaybackStrategy_DestroyTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    OH_AVErrCode err = OH_AVPlaybackStrategy_Destroy(strategy);
    ASSERT_EQ(err, AV_ERR_OK);
    err = OH_AVPlaybackStrategy_Destroy(nullptr);
    ASSERT_EQ(err, AV_ERR_INVALID_VAL);
}

/**
 * @tc.name: OH_AVPlayer_SetPlaybackStrategyTest
 * @tc.desc: Verify setting playback strategy with valid and invalid inputs.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, OH_AVPlayer_SetPlaybackStrategyTest, TestSize.Level1)
{
    OH_AVPlayer* player = OH_AVPlayer_Create();
    ASSERT_NE(player, nullptr);
    player->state_ = PLAYER_INITIALIZED;
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    OH_AVErrCode err = OH_AVPlayer_SetPlaybackStrategy(player, strategy);
    ASSERT_EQ(err, AV_ERR_OK);
    err = OH_AVPlayer_SetPlaybackStrategy(nullptr, strategy);
    ASSERT_EQ(err, AV_ERR_INVALID_VAL);
    err = OH_AVPlayer_SetPlaybackStrategy(player, nullptr);
    ASSERT_EQ(err, AV_ERR_INVALID_VAL);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: PreferredWidth_SetGetTest
 * @tc.desc: Verify setting and getting preferred width.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, PreferredWidth_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    uint32_t width = 1920;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredWidth(strategy, width), AV_ERR_OK);
    uint32_t outWidth = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredWidth(strategy, &outWidth), AV_ERR_OK);
    EXPECT_EQ(outWidth, width);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: PreferredHeight_SetGetTest
 * @tc.desc: Verify setting and getting preferred height.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, PreferredHeight_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    uint32_t height = 1080;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredHeight(strategy, height), AV_ERR_OK);
    uint32_t outHeight = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredHeight(strategy, &outHeight), AV_ERR_OK);
    EXPECT_EQ(outHeight, height);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: PreferredBufferDuration_SetGetTest
 * @tc.desc: Verify setting and getting preferred buffer duration.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, PreferredBufferDuration_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    uint32_t duration = 5000;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDuration(strategy, duration), AV_ERR_OK);
    uint32_t outDuration = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredBufferDuration(strategy, &outDuration), AV_ERR_OK);
    EXPECT_EQ(outDuration, duration);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: PreferredBufferDurationForPlaying_SetGetTest
 * @tc.desc: Verify setting and getting preferred buffer duration for playing.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, PreferredBufferDurationForPlaying_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    double value = 2.5;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredBufferDurationForPlaying(strategy, value), AV_ERR_OK);
    double outValue = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredBufferDurationForPlaying(strategy, &outValue), AV_ERR_OK);
    EXPECT_DOUBLE_EQ(outValue, value);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: ThresholdForAutoQuickPlay_SetGetTest
 * @tc.desc: Verify setting and getting threshold for auto quick play.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, ThresholdForAutoQuickPlay_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    double threshold = 0.8;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetThresholdForAutoQuickPlay(strategy, threshold), AV_ERR_OK);
    double outThreshold = 0;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetThresholdForAutoQuickPlay(strategy, &outThreshold), AV_ERR_OK);
    EXPECT_DOUBLE_EQ(outThreshold, threshold);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: PreferredHdr_SetGetTest
 * @tc.desc: Verify setting and getting preferred HDR flag.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, PreferredHdr_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredHdr(strategy, true), AV_ERR_OK);
    bool enabled = false;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredHdr(strategy, &enabled), AV_ERR_OK);
    EXPECT_TRUE(enabled);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: ShowFirstFrameOnPrepare_SetGetTest
 * @tc.desc: Verify setting and getting show-first-frame-on-prepare option.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, ShowFirstFrameOnPrepare_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetShowFirstFrameOnPrepare(strategy, true), AV_ERR_OK);
    bool enabled = false;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetShowFirstFrameOnPrepare(strategy, &enabled), AV_ERR_OK);
    EXPECT_TRUE(enabled);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: SuperResolution_SetGetTest
 * @tc.desc: Verify setting and getting super resolution option.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, SuperResolution_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetSuperResolution(strategy, true), AV_ERR_OK);
    bool enabled = false;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetSuperResolution(strategy, &enabled), AV_ERR_OK);
    EXPECT_TRUE(enabled);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: MutedMediaType_SetGetTest
 * @tc.desc: Verify setting and getting muted media type.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, MutedMediaType_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    OHOS::Media::MediaType type = OHOS::Media::MediaType::MEDIA_TYPE_AUD;
    EXPECT_EQ(OH_AVPlaybackStrategy_SetMutedMediaType(strategy, type), AV_ERR_OK);
    OHOS::Media::MediaType outType;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetMutedMediaType(strategy, &outType), AV_ERR_OK);
    EXPECT_EQ(outType, type);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: PreferredAudioLanguage_SetGetTest
 * @tc.desc: Verify setting and getting preferred audio language.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, PreferredAudioLanguage_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    const char* lang = "en-US";
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredAudioLanguage(strategy, lang), AV_ERR_OK);
    const char* outLang = nullptr;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredAudioLanguage(strategy, &outLang), AV_ERR_OK);
    EXPECT_STREQ(outLang, lang);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: PreferredSubtitleLanguage_SetGetTest
 * @tc.desc: Verify setting and getting preferred subtitle language.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, PreferredSubtitleLanguage_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    const char* lang = "zh-CN";
    EXPECT_EQ(OH_AVPlaybackStrategy_SetPreferredSubtitleLanguage(strategy, lang), AV_ERR_OK);
    const char* outLang = nullptr;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetPreferredSubtitleLanguage(strategy, &outLang), AV_ERR_OK);
    EXPECT_STREQ(outLang, lang);
    OH_AVPlaybackStrategy_Destroy(strategy);
}

/**
 * @tc.name: KeepDecodingOnMute_SetGetTest
 * @tc.desc: Verify setting and getting keep-decoding-on-mute flag.
 * @tc.type: FUNC
 */
HWTEST_F(AVPlaybackStrategyUnitTest, KeepDecodingOnMute_SetGetTest, TestSize.Level1)
{
    OH_AVPlaybackStrategy* strategy = OH_AVPlaybackStrategy_Create();
    ASSERT_NE(strategy, nullptr);
    EXPECT_EQ(OH_AVPlaybackStrategy_SetKeepDecodingOnMute(strategy, true), AV_ERR_OK);
    bool enabled = false;
    EXPECT_EQ(OH_AVPlaybackStrategy_GetKeepDecodingOnMute(strategy, &enabled), AV_ERR_OK);
    EXPECT_TRUE(enabled);
    OH_AVPlaybackStrategy_Destroy(strategy);
}