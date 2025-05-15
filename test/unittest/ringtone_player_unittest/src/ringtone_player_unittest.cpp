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
#include "ringtone_player_unittest.h"
#include "ringtone_player_impl.h"

using namespace OHOS::AbilityRuntime;
using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Media {
void RingtonePlayerUnittest::SetUpTestCase(void) {}
void RingtonePlayerUnittest::TearDownTestCase(void) {}
void RingtonePlayerUnittest::SetUp(void) {}
void RingtonePlayerUnittest::TearDown(void) {}

/**
 * @tc.name  : Test MediaRingtonePlayer
 * @tc.number: RingtonePlayerGetHapticUriForAudioUri_001
 * @tc.desc  : Test MediaRingtonePlayer interface, 1.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerGetHapticUriForAudioUri_001, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    auto mockPtr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_CALL(*mockPtr, GetDefaultRingtoneUri(_)).WillRepeatedly(Return("testfile.ogg"));
    auto ret = ringtonePlayerImpl_->GetHapticUriForAudioUri("testfile.ogg");
    EXPECT_NE(ret, "testfile.ogg");
}

/**
 * @tc.name  : Test InitDatabaseTool
 * @tc.number: RingtonePlayerInitDatabaseTool_001
 * @tc.desc  : Test InitDatabaseTool interface, 1.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerInitDatabaseTool_001, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    ringtonePlayerImpl_->databaseTool_.isInitialized = true;
    auto ret = ringtonePlayerImpl_->InitDatabaseTool();
    EXPECT_EQ(ret, true);
}

/**
 * @tc.name  : Test GetHapticSettings
 * @tc.number: RingtonePlayerGetHapticSettings_001
 * @tc.desc  : Test GetHapticSettings interface, 1.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerGetHapticSettings_001, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    auto mockPtr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_CALL(*mockPtr, GetDefaultRingtoneUri(_)).WillRepeatedly(Return(""));
    std::string audioUri = "";
    bool mute = false;
    auto ret = ringtonePlayerImpl_->GetHapticSettings(audioUri, mute);
    EXPECT_EQ(ret.hapticsUri, "");
}

/**
 * @tc.name  : Test InitPlayer
 * @tc.number: RingtonePlayerInitPlayer_001
 * @tc.desc  : Test InitPlayer interface, 4.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerInitPlayer_001, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    auto mockPtr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_CALL(*mockPtr, GetDefaultRingtoneUri(_)).WillRepeatedly(Return(""));
    auto mockAudioHapticManager = std::make_shared<MockAudioHapticManager>();
    EXPECT_CALL(*(mockAudioHapticManager), RegisterSource(_,_)).WillRepeatedly(Return(1));
    std::shared_ptr<MockAudioHapticPlayer> player = std::make_shared<MockAudioHapticPlayer>();
    ASSERT_NE(player, nullptr);
    EXPECT_CALL(*(mockAudioHapticManager), CreatePlayer(_,_)).WillRepeatedly(Return(player));
    ringtonePlayerImpl_->audioHapticManager_ = mockAudioHapticManager;
    EXPECT_CALL(*player, Prepare()).WillRepeatedly(Return(-1));
    std::string audioUri = "no_ring_sound";
    ringtonePlayerImpl_->configuredUri_ = audioUri;
    ToneHapticsSettings settings;
    AudioHapticPlayerOptions options;
    ringtonePlayerImpl_->InitPlayer(audioUri, settings, options);
    EXPECT_NE(ringtonePlayerImpl_->player_, nullptr);
}

/**
 * @tc.name  : Test Configure
 * @tc.number: RingtonePlayerConfigure_001
 * @tc.desc  : Test Configure interface, 2.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerConfigure_001, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    float volume = 0.5f;
    bool loop = true;
    ringtonePlayerImpl_->configuredUri_ = "no_ring_sound";
    ringtonePlayerImpl_->ringtoneState_ = RingtoneState::STATE_RUNNING;
    auto ret = ringtonePlayerImpl_->Configure(volume, loop);
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test Start
 * @tc.number: RingtonePlayerStart_001
 * @tc.desc  : Test Start interface, 2.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerStart_001, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    std::shared_ptr<MockAudioHapticPlayer> player = std::make_shared<MockAudioHapticPlayer>();
    ASSERT_NE(player, nullptr);
    ringtonePlayerImpl_->player_ = player;
    ringtonePlayerImpl_->databaseTool_.isInitialized = true;
    ringtonePlayerImpl_->ringtoneState_ = RingtoneState::STATE_PREPARED;
    ringtonePlayerImpl_->specifyRingtoneUri_ = "-1";
    ringtonePlayerImpl_->configuredUri_ = "test_invailed";
    auto ret = ringtonePlayerImpl_->Start();
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test Start
 * @tc.number: RingtonePlayerStart_002
 * @tc.desc  : Test Start interface, 2.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerStart_002, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    std::shared_ptr<MockAudioHapticPlayer> player = std::make_shared<MockAudioHapticPlayer>();
    ASSERT_NE(player, nullptr);
    ringtonePlayerImpl_->player_ = player;
    ringtonePlayerImpl_->databaseTool_.isInitialized = true;
    ringtonePlayerImpl_->ringtoneState_ = RingtoneState::STATE_PREPARED;
    ringtonePlayerImpl_->specifyRingtoneUri_ = "test_ring_sound";
    auto ret = ringtonePlayerImpl_->Start();
    EXPECT_NE(ret, 0);
}

/**
 * @tc.name  : Test Stop
 * @tc.number: RingtonePlayerStop_001
 * @tc.desc  : Test Stop interface, 3.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerStop_001, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    std::shared_ptr<MockAudioHapticPlayer> player = std::make_shared<MockAudioHapticPlayer>();
    ASSERT_NE(player, nullptr);
    ringtonePlayerImpl_->player_ = player;
    auto audioRenderer =  std::make_unique<MockAudioRenderer>();
    EXPECT_CALL(*audioRenderer, Stop()).WillRepeatedly(Return(false));
    ringtonePlayerImpl_->audioRenderer_ = std::move(audioRenderer);
    ringtonePlayerImpl_->databaseTool_.isInitialized = true;
    ringtonePlayerImpl_->ringtoneState_ = RingtoneState::STATE_RUNNING;
    ringtonePlayerImpl_->specifyRingtoneUri_ = "test_ring_sound";
    ringtonePlayerImpl_->configuredUri_ = "no_ring_sound";
    auto ret = ringtonePlayerImpl_->Start();
    EXPECT_NE(ret, 0);
}

/**
 * @tc.name  : Test Release
 * @tc.number: RingtonePlayerRelease_001
 * @tc.desc  : Test Release interface, 3.
 */
HWTEST_F(RingtonePlayerUnittest, RingtonePlayerRelease_001, TestSize.Level0)
{
    auto conText_ = std::make_shared<MockContext>();
    auto sysSoundMgr = std::make_shared<MockSystemSoundManagerImpl>();
    EXPECT_NE(conText_, nullptr);
    EXPECT_NE(sysSoundMgr, nullptr);
    RingtoneType type = RINGTONE_TYPE_SIM_CARD_0;
    auto ringtonePlayerImpl_ = std::make_shared<RingtonePlayerImpl>(conText_, *sysSoundMgr, type);
    ASSERT_NE(ringtonePlayerImpl_, nullptr);
    std::shared_ptr<MockAudioHapticPlayer> player = std::make_shared<MockAudioHapticPlayer>();
    ASSERT_NE(player, nullptr);
    ringtonePlayerImpl_->player_ = player;
    auto audioRenderer =  std::make_unique<MockAudioRenderer>();
    EXPECT_CALL(*audioRenderer, Release()).WillRepeatedly(Return(false));
    ringtonePlayerImpl_->audioRenderer_ = std::move(audioRenderer);
    ringtonePlayerImpl_->databaseTool_.isInitialized = true;
    ringtonePlayerImpl_->ringtoneState_ = RingtoneState::STATE_RUNNING;
    ringtonePlayerImpl_->specifyRingtoneUri_ = "test_ring_sound";
    ringtonePlayerImpl_->configuredUri_ = "no_ring_sound";
    auto ret = ringtonePlayerImpl_->Release();
    EXPECT_EQ(ret, 0);
}
} // namespace Media
} // namespace OHOS
