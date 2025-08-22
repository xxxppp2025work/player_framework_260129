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

#include "audio_haptic_manager_impl_unit_test.h"

#include "audio_haptic_player_impl.h"
#include "audio_haptic_test_common.h"

#include "media_errors.h"
#include <fcntl.h>
#include <sys/stat.h>

namespace OHOS {
namespace Media {
using namespace std;
using namespace testing::ext;
using namespace Security::AccessToken;
using Security::AccessToken::AccessTokenID;

const std::string AUDIO_TEST_URI = "ringtone.ogg";
const std::string HAPTIC_TEST_URI = "ringtone.json";
const std::string HAPTIC_TEST_EFFECT_ID = "haptic.clock.timer";
const std::int32_t MAX_PLAYER_NUM = 128;

static std::shared_ptr<AudioHapticManagerImpl> g_audioHapticManagerImpl = nullptr;

void AudioHapticManagerImplUnitTest::SetUpTestCase(void)
{
    g_audioHapticManagerImpl = std::make_shared<AudioHapticManagerImpl>();
    ASSERT_NE(g_audioHapticManagerImpl, nullptr);
}

void AudioHapticManagerImplUnitTest::TearDownTestCase(void)
{
}

void AudioHapticManagerImplUnitTest::SetUp(void) {}

void AudioHapticManagerImplUnitTest::TearDown(void) {}

/**
* @tc.name  : Test RegisterSource API
* @tc.number: AudioHapticManagerImpl_RegisterSource_001
* @tc.desc  : Test AudioHapticManagerImpl RegisterSource interface
*/
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSource_001, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);

    int32_t sourceId1 = g_audioHapticManagerImpl->RegisterSource("", HAPTIC_TEST_URI);    EXPECT_EQ(sourceId1, 1); 
    int32_t sourceId2 = g_audioHapticManagerImpl->RegisterSource("fd:/", HAPTIC_TEST_URI);
    EXPECT_EQ(sourceId2, 2);
    int32_t sourceId3 = g_audioHapticManagerImpl->RegisterSource("fd://abc", HAPTIC_TEST_URI);
    EXPECT_EQ(sourceId3, 3);
    int32_t sourceId4 = g_audioHapticManagerImpl->RegisterSource("FD://3", HAPTIC_TEST_URI);
    EXPECT_EQ(sourceId4, 4);
    int32_t sourceId5 = g_audioHapticManagerImpl->RegisterSource("fd:3", HAPTIC_TEST_URI);
    EXPECT_EQ(sourceId5, 5);
    int32_t sourceId6 = g_audioHapticManagerImpl->RegisterSource("file://3", HAPTIC_TEST_URI);
    EXPECT_EQ(sourceId6, 6);
    int32_t sourceId7 = g_audioHapticManagerImpl->RegisterSource("fd://999", HAPTIC_TEST_URI);
    EXPECT_EQ(sourceId7, 7);
}

/**
 * @tc.name  : Test AudioHapticManagerImpl RegisterSourceWithEffectId API
 * @tc.number: AudioHapticManagerImpl_RegisterSourceWithEffectId_001
 * @tc.desc  : Verify it skips occupied player slots using while loop
 */
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSourceWithEffectId_001, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    g_audioHapticManagerImpl->curPlayerIndex_ = 0;
    g_audioHapticManagerImpl->curPlayerCount_ = 1;
    AudioSource audioSrc = {.audioUri = "dummy"};
    HapticSource hapticSrc = {.effectId = "dummy"};
    g_audioHapticManagerImpl->audioHapticPlayerMap_[0] = 
        std::make_shared<AudioHapticPlayerInfo>(audioSrc, hapticSrc,
            AUDIO_LATENCY_MODE_FAST, AudioStandard::StreamUsage::STREAM_USAGE_MUSIC);
    int32_t result = g_audioHapticManagerImpl->RegisterSourceWithEffectId(
        "valid_audio_uri", "valid_effect_id");
    EXPECT_NE(result, INVALID_SOURCE_ID);                    
}

/**
* @tc.name  : Test AudioHapticManagerImpl RegisterSourceWithEffectId API
* @tc.number: AudioHapticManagerImpl_RegisterSourceWithEffectId_002
* @tc.desc  : Test AudioHapticManagerImpl RegisterSourceWithEffectId interface
*/
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSourceWithEffectId_002, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    std::string emptyEffectID = "";
    std::string validAudioUri = "valid_audio_uri";
    int32_t result = g_audioHapticManagerImpl->RegisterSourceWithEffectId(validAudioUri, emptyEffectID);
    EXPECT_EQ(result, INVALID_SOURCE_ID);
}

/**
* @tc.name  : Test AudioHapticManagerImpl RegisterSourceWithEffectId API
* @tc.number: AudioHapticManagerImpl_RegisterSourceWithEffectId_003
* @tc.desc  : Test AudioHapticManagerImpl RegisterSourceWithEffectId interface
*/
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSourceWithEffectId_003, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    std::string validEffectID = "valid_effect_id";
    std::string validAudioUri = "valid_audio_uri";
    g_audioHapticManagerImpl->curPlayerCount_ = 128;
    int32_t result = g_audioHapticManagerImpl->RegisterSourceWithEffectId(validAudioUri, validEffectID);
    EXPECT_EQ(result, INVALID_SOURCE_ID);
}

/**
* @tc.name  : Test AudioHapticManagerImpl RegisterSourceWithEffectId API
* @tc.number: AudioHapticManagerImpl_RegisterSourceWithEffectId_004
* @tc.desc  : Test AudioHapticManagerImpl RegisterSourceWithEffectId interface
*/
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSourceWithEffectId_004, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    std::string validEffectID = "valid_effect_id";
    std::string validAudioUri = "valid_audio_uri";
    g_audioHapticManagerImpl->curPlayerCount_ = 0;
    int32_t result = g_audioHapticManagerImpl->RegisterSourceWithEffectId(validAudioUri, validEffectID);
    EXPECT_NE(result, INVALID_SOURCE_ID);
    EXPECT_EQ(g_audioHapticManagerImpl->curPlayerCount_, 1);
}

/**
 * @tc.name  : Test AudioHapticManagerImpl RegisterSourceFromFd API
 * @tc.number: AudioHapticManagerImpl_RegisterSourceFromFd_001
 * @tc.desc  : Test AudioHapticManagerImpl RegisterSourceFromFd interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSourceFromFd_001, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    g_audioHapticManagerImpl->curPlayerCount_ = MAX_PLAYER_NUM;
    AudioHapticFileDescriptor audioFd = {.fd = 3, .length = 100, .offset = 0};
    AudioHapticFileDescriptor hapticFd = {.fd = 4, .length = 50, .offset = 0};
    int32_t sourceId = g_audioHapticManagerImpl->RegisterSourceFromFd(audioFd, hapticFd);
    EXPECT_EQ(sourceId, INVALID_SOURCE_ID);
}

/**
 * @tc.name  : Test AudioHapticManagerImpl RegisterSourceFromFd API
 * @tc.number: AudioHapticManagerImpl_RegisterSourceFromFd_002
 * @tc.desc  : Test AudioHapticManagerImpl RegisterSourceFromFd interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSourceFromFd_002, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    AudioHapticFileDescriptor audioFd = {.fd = -1, .length = 100, .offset = 0};
    AudioHapticFileDescriptor hapticFd = {.fd = 4, .length = 50, .offset = 0};
    int32_t sourceId = g_audioHapticManagerImpl->RegisterSourceFromFd(audioFd, hapticFd);
    EXPECT_EQ(sourceId, INVALID_SOURCE_ID);
}

/**
 * @tc.name  : Test AudioHapticManagerImpl RegisterSourceFromFd API
 * @tc.number: AudioHapticManagerImpl_RegisterSourceFromFd_003
 * @tc.desc  : Test AudioHapticManagerImpl RegisterSourceFromFd interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSourceFromFd_003, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    AudioHapticFileDescriptor audioFd = {.fd = 3, .length = 100, .offset = 0};
    AudioHapticFileDescriptor hapticFd = {.fd = -1, .length = 50, .offset = 0};
    int32_t sourceId = g_audioHapticManagerImpl->RegisterSourceFromFd(audioFd, hapticFd);
    EXPECT_EQ(sourceId, INVALID_SOURCE_ID);
}

/**
 * @tc.name  : Test AudioHapticManagerImpl RegisterSourceFromFd API
 * @tc.number: AudioHapticManagerImpl_RegisterSourceFromFd_004
 * @tc.desc  : Test AudioHapticManagerImpl RegisterSourceFromFd interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, RegisterSourceFromFd_004, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    g_audioHapticManagerImpl->curPlayerCount_ = 0;
    AudioHapticFileDescriptor audioFd = {.fd = 3, .length = 100, .offset = 0};
    AudioHapticFileDescriptor hapticFd = {.fd = 4, .length = 50, .offset = 0};
    int32_t sourceId = g_audioHapticManagerImpl->RegisterSourceFromFd(audioFd, hapticFd);
    EXPECT_NE(sourceId, INVALID_SOURCE_ID);
}

/**
 * @tc.name  : Test CheckAudioLatencyMode API
 * @tc.number: AudioHapticManagerImpl_CheckAudioLatencyMode_001
 * @tc.desc  : Test CheckAudioLatencyMode interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, CheckAudioLatencyMode_001, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);

    int32_t sourceId = 0;
    AudioLatencyMode invalidMode = static_cast<AudioLatencyMode>(-1);
    bool result = g_audioHapticManagerImpl->CheckAudioLatencyMode(sourceId, invalidMode);
    EXPECT_FALSE(result);
}

/**
 * @tc.name  : Test CheckAudioLatencyMode API
 * @tc.number: AudioHapticManagerImpl_CheckAudioLatencyMode_002
 * @tc.desc  : Test CheckAudioLatencyMode interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, CheckAudioLatencyMode_002, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    int32_t sourceId = 0; 
    auto it = g_audioHapticManagerImpl->audioHapticPlayerMap_.find(sourceId);
    ASSERT_NE(it, g_audioHapticManagerImpl->audioHapticPlayerMap_.end());
    ASSERT_NE(it->second, nullptr);
    it->second->hapticSource_.effectId = "effect_001";
    AudioLatencyMode normalMode = AUDIO_LATENCY_MODE_NORMAL;
    bool result = g_audioHapticManagerImpl->CheckAudioLatencyMode(sourceId, normalMode);
    EXPECT_FALSE(result);
}

/**
 * @tc.name  : Test CheckAudioLatencyMode API
 * @tc.number: AudioHapticManagerImpl_CheckAudioLatencyMode_003
 * @tc.desc  : Test CheckAudioLatencyMode interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, CheckAudioLatencyMode_003, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    int32_t sourceId = 0;
    auto it = g_audioHapticManagerImpl->audioHapticPlayerMap_.find(sourceId);
    ASSERT_NE(it, g_audioHapticManagerImpl->audioHapticPlayerMap_.end());
    ASSERT_NE(it->second, nullptr);
    it->second->hapticSource_.effectId = "effect_001";
    AudioLatencyMode fastMode = AUDIO_LATENCY_MODE_FAST;
    bool result = g_audioHapticManagerImpl->CheckAudioLatencyMode(sourceId, fastMode);
    EXPECT_TRUE(result);
}

/**
 * @tc.name  : Test CheckAudioLatencyMode API
 * @tc.number: AudioHapticManagerImpl_CheckAudioLatencyMode_004
 * @tc.desc  : Test CheckAudioLatencyMode interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, CheckAudioLatencyMode_004, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    int32_t sourceId = 0;
    auto it = g_audioHapticManagerImpl->audioHapticPlayerMap_.find(sourceId);
    ASSERT_NE(it, g_audioHapticManagerImpl->audioHapticPlayerMap_.end());
    ASSERT_NE(it->second, nullptr);
    it->second->hapticSource_.effectId = "";
    AudioLatencyMode normalMode = AUDIO_LATENCY_MODE_NORMAL;
    bool result = g_audioHapticManagerImpl->CheckAudioLatencyMode(sourceId, normalMode);
    EXPECT_TRUE(result);
}

/**
 * @tc.name  : Test CheckAudioLatencyMode API
 * @tc.number: AudioHapticManagerImpl_CheckAudioLatencyMode_005
 * @tc.desc  : Test CheckAudioLatencyMode interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, CheckAudioLatencyMode_005, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    int32_t sourceId = 0;
    auto it = g_audioHapticManagerImpl->audioHapticPlayerMap_.find(sourceId);
    ASSERT_NE(it, g_audioHapticManagerImpl->audioHapticPlayerMap_.end());
    ASSERT_NE(it->second, nullptr);
    it->second->hapticSource_.effectId = "";  
    AudioLatencyMode fastMode = AUDIO_LATENCY_MODE_FAST; 

    bool result = g_audioHapticManagerImpl->CheckAudioLatencyMode(sourceId, fastMode);
    EXPECT_TRUE(result);
}

/**
 * @tc.name  : Test SetAudioLatencyMode API
 * @tc.number: AudioHapticManagerImpl_SetAudioLatencyMode_001
 * @tc.desc  : Test SetAudioLatencyMode interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, SetAudioLatencyMode_001, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    int32_t invalidSourceId = 999; 
    AudioLatencyMode mode = AUDIO_LATENCY_MODE_NORMAL;
    int32_t result = g_audioHapticManagerImpl->SetAudioLatencyMode(invalidSourceId, mode);
    EXPECT_EQ(result, MSERR_INVALID_VAL);
}

/**
 * @tc.name  : Test SetAudioLatencyMode API
 * @tc.number: AudioHapticManagerImpl_SetAudioLatencyMode_002
 * @tc.desc  : Test SetAudioLatencyMode interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, SetAudioLatencyMode_002, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    int32_t sourceId = 0;
    AudioLatencyMode mode = AUDIO_LATENCY_MODE_NORMAL;
    g_audioHapticManagerImpl->audioHapticPlayerMap_[sourceId] = nullptr;
    int32_t result = g_audioHapticManagerImpl->SetAudioLatencyMode(sourceId, mode);
    EXPECT_EQ(result, MSERR_INVALID_VAL);
}

/**
 * @tc.name  : Test SetAudioLatencyMode API
 * @tc.number: AudioHapticManagerImpl_SetAudioLatencyMode_003
 * @tc.desc  : Test SetAudioLatencyMode interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, SetAudioLatencyMode_003, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    AudioLatencyMode invalidMode = static_cast<AudioLatencyMode>(-1); 
    AudioHapticFileDescriptor audioFd = {.fd = 3, .length = 100, .offset = 0};
    AudioHapticFileDescriptor hapticFd = {.fd = 4, .length = 50, .offset = 0};
    int32_t registeredId = g_audioHapticManagerImpl->RegisterSourceFromFd(audioFd, hapticFd);
    int32_t result = g_audioHapticManagerImpl->SetAudioLatencyMode(registeredId, invalidMode);
    EXPECT_EQ(result, MSERR_INVALID_VAL);
}

/**
 * @tc.name  : Test CheckAudioStreamUsage API
 * @tc.number: AudioHapticManagerImpl_CheckAudioStreamUsage_001
 * @tc.desc  : Test CheckAudioStreamUsage interface expect enter default
 */
HWTEST_F(AudioHapticManagerImplUnitTest, CheckAudioStreamUsage_001, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    AudioStandard::StreamUsage usage = AudioStandard::STREAM_USAGE_ULTRASONIC;
    bool result = g_audioHapticManagerImpl->CheckAudioStreamUsage(usage);
    EXPECT_FALSE(result); 
}

/**
 * @tc.name  : Test SetStreamUsage API
 * @tc.number: AudioHapticManagerImpl_SetStreamUsage_001
 * @tc.desc  : Test SetStreamUsage interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, SetStreamUsage_001, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    int32_t invalidSourceId = 999; 
    AudioStandard::StreamUsage usage = AudioStandard::STREAM_USAGE_MUSIC; 
    int32_t result = g_audioHapticManagerImpl->SetStreamUsage(invalidSourceId, usage);
    EXPECT_EQ(result, MSERR_INVALID_VAL);
}

/**
 * @tc.name  : Test SetStreamUsage API
 * @tc.number: AudioHapticManagerImpl_SetStreamUsage_002
 * @tc.desc  : Test SetStreamUsage interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, SetStreamUsage_002, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    AudioHapticFileDescriptor audioFd = {.fd = 3, .length = 100, .offset = 0};
    AudioHapticFileDescriptor hapticFd = {.fd = 4, .length = 50, .offset = 0};
    int32_t sourceId = g_audioHapticManagerImpl->RegisterSourceFromFd(audioFd, hapticFd);
    EXPECT_NE(sourceId, INVALID_SOURCE_ID); 
    AudioStandard::StreamUsage invalidUsage = AudioStandard::STREAM_USAGE_ULTRASONIC;
    int32_t result = g_audioHapticManagerImpl->SetStreamUsage(sourceId, invalidUsage);
    EXPECT_EQ(result, MSERR_INVALID_VAL);
}

/**
 * @tc.name  : Test SetStreamUsage API
 * @tc.number: AudioHapticManagerImpl_SetStreamUsage_003
 * @tc.desc  : Test SetStreamUsage interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, SetStreamUsage_003, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    int32_t sourceId = 0; 
    AudioStandard::StreamUsage usage = AudioStandard::STREAM_USAGE_MUSIC;
    g_audioHapticManagerImpl->audioHapticPlayerMap_[sourceId] = nullptr;
    int32_t result = g_audioHapticManagerImpl->SetStreamUsage(sourceId, usage);
    EXPECT_EQ(result, MSERR_INVALID_VAL);
}

/**
 * @tc.name  : Test ReleasePlayerInfo API
 * @tc.number: AudioHapticManagerImpl_ReleasePlayerInfo_001
 * @tc.desc  : Test ReleasePlayerInfo interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, ReleasePlayerInfo_001, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    std::shared_ptr<AudioHapticPlayerInfo> nullInfo = nullptr;
    g_audioHapticManagerImpl->ReleasePlayerInfo(nullInfo);
}

/**
 * @tc.name  : Test ReleasePlayerInfo API
 * @tc.number: AudioHapticManagerImpl_ReleasePlayerInfo_002
 * @tc.desc  : Test ReleasePlayerInfo interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, ReleasePlayerInfo_002, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    auto info = std::make_shared<AudioHapticPlayerInfo>();
    info->audioSource_.audioUri = "fd:/100";
    g_audioHapticManagerImpl->ReleasePlayerInfo(info);
}

/**
 * @tc.name  : Test ReleasePlayerInfo API
 * @tc.number: AudioHapticManagerImpl_ReleasePlayerInfo_003
 * @tc.desc  : Test ReleasePlayerInfo interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, ReleasePlayerInfo_003, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    auto info = std::make_shared<AudioHapticPlayerInfo>();
    info->audioSource_.audioUri = "";
    info->audioSource_.fd = 100;  
    g_audioHapticManagerImpl->ReleasePlayerInfo(info);
}

/**
 * @tc.name  : Test ReleasePlayerInfo API
 * @tc.number: AudioHapticManagerImpl_ReleasePlayerInfo_004
 * @tc.desc  : Test ReleasePlayerInfo interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, ReleasePlayerInfo_004, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    auto info = std::make_shared<AudioHapticPlayerInfo>();
    info->hapticSource_.hapticUri = "fd:/100";  
    info->hapticSource_.fd = FILE_DESCRIPTOR_INVALID;  
    g_audioHapticManagerImpl->ReleasePlayerInfo(info);
}

/**
 * @tc.name  : Test ReleasePlayerInfo API
 * @tc.number: AudioHapticManagerImpl_ReleasePlayerInfo_005
 * @tc.desc  : Test ReleasePlayerInfo interface
 */
HWTEST_F(AudioHapticManagerImplUnitTest, ReleasePlayerInfo_005, TestSize.Level4)
{
    EXPECT_NE(g_audioHapticManagerImpl, nullptr);
    auto info = std::make_shared<AudioHapticPlayerInfo>();
    info->hapticSource_.fd = 100;  
    info->hapticSource_.hapticUri = "";
    info->audioSource_.audioUri = "";
    info->audioSource_.fd = FILE_DESCRIPTOR_INVALID;
    g_audioHapticManagerImpl->ReleasePlayerInfo(info);
}
} // namespace Media
} // namespace OHOS