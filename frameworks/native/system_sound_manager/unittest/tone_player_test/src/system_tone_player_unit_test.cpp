/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include "system_tone_player_unit_test.h"
#include "system_tone_player_impl.h"

using namespace OHOS::AbilityRuntime;
using namespace testing::ext;

namespace OHOS {
namespace Media {
void SystemTonePlayerUnitTest::SetUpTestCase(void) {}
void SystemTonePlayerUnitTest::TearDownTestCase(void) {}
void SystemTonePlayerUnitTest::SetUp(void) {}
void SystemTonePlayerUnitTest::TearDown(void) {}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_001
 * @tc.desc  : Test CreatePlayerWithOptions. Returns MSERR_OK.
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_001, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    AudioHapticPlayerOptions options = { false, false};
    int32_t result = systemTonePlayerImpl_->CreatePlayerWithOptions(options);
    EXPECT_EQ(result, MSERR_OPEN_FILE_FAILED);
}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_002
 * @tc.desc  : Test GetMuteHapticsValue. Returns true.
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_002, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    auto temp = systemSoundMgr_->SetRingerMode(AudioStandard::AudioRingerMode::RINGER_MODE_SILENT);
    EXPECT_EQ(temp, MSERR_OK);
    bool result = systemTonePlayerImpl_->GetMuteHapticsValue();
    EXPECT_EQ(result, true);
}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_003
 * @tc.desc  : Test GetMuteHapticsValue. Returns false.
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_003, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    auto temp = systemSoundMgr_->SetRingerMode(AudioStandard::AudioRingerMode::RINGER_MODE_NORMAL);
    EXPECT_EQ(temp, MSERR_OK);
    bool result = systemTonePlayerImpl_->GetMuteHapticsValue();
    EXPECT_EQ(result, false);
}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_004
 * @tc.desc  : Test GetNewHapticUriForAudioUri. Returns NewHapticsUri.
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_004, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = "/media/audio/test.ogg";
    std::string ringtonePath = "/media/audio/";
    std::string hapticsPath = "/media/haptics/";
    std::string result = systemTonePlayerImpl_->GetNewHapticUriForAudioUri(audioUri, ringtonePath, hapticsPath);
    EXPECT_EQ(result,"");
}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_005
 * @tc.desc  : Test GetNewHapticUriForAudioUri. Returns NewHapticsUri.
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_005, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = "/media/audio/test.oggg";
    std::string ringtonePath = "/media/audio/";
    std::string hapticsPath = "/media/haptics/";
    std::string result = systemTonePlayerImpl_->GetNewHapticUriForAudioUri(audioUri, ringtonePath, hapticsPath);
    EXPECT_EQ(result,"");
}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_006
 * @tc.desc  : Test GetNewHapticUriForAudioUri. Returns NewHapticsUri.
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_006, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = ".ogg";
    std::string ringtonePath = ".";
    std::string hapticsPath = ".";
    std::string result = systemTonePlayerImpl_->GetNewHapticUriForAudioUri(audioUri, ringtonePath, hapticsPath);
    EXPECT_EQ(result,"");
}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_007
 * @tc.desc  : Test GetNewHapticUriForAudioUri. Returns NewHapticsUri.
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_007, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = "/";
    std::string ringtonePath = "/";
    std::string hapticsPath = "/";
    std::string result = systemTonePlayerImpl_->GetNewHapticUriForAudioUri(audioUri, ringtonePath, hapticsPath);
    EXPECT_EQ(result,"");
}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_008
 * @tc.desc  : Test GetNewHapticUriForAudioUri. Returns void.
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_008, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = "/media/audio/test.ogg";
    std::map<ToneHapticsFeature, std::string> hapticsUriMap;
    hapticsUriMap[ToneHapticsFeature::STANDARD] = "test1";
    hapticsUriMap[ToneHapticsFeature::GENTLE] = "test2";
    systemTonePlayerImpl_->GetNewHapticUriForAudioUri(audioUri, hapticsUriMap);
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::STANDARD],"test1");
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::GENTLE],"test2");
}

/**
 * @tc.name  : Test MediaTonePlayer
 * @tc.number: Media_TonePlayert_009
 * @tc.desc  : Test GetNewHapticUriForAudioUri. Returns void
 */
HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_009, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = ".og";
    std::map<ToneHapticsFeature, std::string> hapticsUriMap;
    hapticsUriMap[ToneHapticsFeature::STANDARD] = "test1";
    hapticsUriMap[ToneHapticsFeature::GENTLE] = "test2";
    systemTonePlayerImpl_->GetHapticUriForAudioUri(audioUri, hapticsUriMap);
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::STANDARD],"test1");
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::GENTLE],"test2");
    audioUri = ".ogg";
    systemTonePlayerImpl_->GetHapticUriForAudioUri(audioUri, hapticsUriMap);
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::STANDARD],"test1");
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::GENTLE],"test2");
    audioUri = "audio.oggg";
    systemTonePlayerImpl_->GetHapticUriForAudioUri(audioUri, hapticsUriMap);
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::STANDARD],"test1");
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::GENTLE],"test2");
    audioUri = "audio.ogg";
    systemTonePlayerImpl_->GetHapticUriForAudioUri(audioUri, hapticsUriMap);
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::STANDARD],"test1");
    EXPECT_EQ(hapticsUriMap[ToneHapticsFeature::GENTLE],"test2");
}

HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_010, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = "/storage/media/local/files/test.ogg";
    std::string result = systemTonePlayerImpl_->ChangeUri(audioUri);
    EXPECT_EQ(result, "/storage/media/local/files/test.ogg");
}

HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_011, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = "/storage/media/local/test.ogg";
    std::string result = systemTonePlayerImpl_->ChangeUri(audioUri);
    EXPECT_EQ(result, "/storage/media/local/test.ogg");
}

HWTEST(SystemTonePlayerUnitTest, Media_TonePlayer_Unit_Test_012, TestSize.Level1)
{
    auto context_ = std::make_shared<ContextImpl>();
    auto systemSoundMgr_ = std::make_shared<SystemSoundManagerImpl>();
    SystemToneType systemToneType = SYSTEM_TONE_TYPE_SIM_CARD_0;
    auto systemTonePlayerImpl_ = std::make_shared<SystemTonePlayerImpl>(context_, *systemSoundMgr_, systemToneType);
    std::string audioUri = "/storage/media/local/files/test.ogg";
    int32_t temp = systemTonePlayerImpl_->InitPlayer(audioUri);
    EXPECT_EQ(temp, MSERR_OK);
    int32_t result = systemTonePlayerImpl_->Prepare();
    EXPECT_EQ(result, MSERR_OK);
    audioUri = "";
    temp = systemTonePlayerImpl_->InitPlayer(audioUri);
    EXPECT_EQ(temp, MSERR_OK);
    result = systemTonePlayerImpl_->Prepare();
    EXPECT_NE(result, MSERR_INVALID_STATE);
}
} // namespace Media
} // namespace OHOS
