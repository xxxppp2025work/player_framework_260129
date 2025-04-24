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

#include "player_mem_manage_unit_test.h"
#include <unistd.h>
#include <functional>
#include "media_log.h"
#include "media_errors.h"
#include "hiplayer_impl.h"

namespace OHOS {
namespace Media {
using namespace std;
using namespace testing::ext;
const std::string MEDIA_ROOT = "/data/test/";
const std::string VIDEO_FILE1 = MEDIA_ROOT + "H264_AAC.mp4";


void PlayerMemManageUnitTest::SetUpTestCase(void)
{
}

void PlayerMemManageUnitTest::TearDownTestCase(void)
{
}

void PlayerMemManageUnitTest::SetUp(void)
{
    playerServerMem_ = std::make_shared<PlayerMemManage>();
    playerServerMem_->probeTaskQueue_ = make_unique<TaskQueue>("test_TaskQueueName");
    playerServerMem_->appStateListener_ = std::make_shared<AppStateListener>();
    testcall1.resetFrontGroundRecall = []() {
        std::cout << "This is a test_lambda function." << std::endl;
    };
    testcall1.resetBackGroundRecall = []() {
        std::cout << "This is a test_lambda function." << std::endl;
    };
    testcall1.resetMemmgrRecall = []() {
        std::cout << "This is a test_lambda function." << std::endl;
    };
    testcall1.recoverRecall = []() {
        std::cout << "This is a test_lambda function." << std::endl;
    };
    testcall1.signAddr = nullptr;
    testcall2.resetFrontGroundRecall = []() {
        std::cout << "This is a test_lambda function." << std::endl;
    };
    testcall2.resetBackGroundRecall = []() {
        std::cout << "This is a test_lambda function." << std::endl;
    };
    testcall2.resetMemmgrRecall = []() {
        std::cout << "This is a test_lambda function." << std::endl;
    };
    testcall2.recoverRecall = []() {
        std::cout << "This is a test_lambda function." << std::endl;
    };
    testcall2.signAddr = nullptr;
}

void PlayerMemManageUnitTest::TearDown(void)
{
    playerServerMem_ = nullptr;
}

/**
 * @tc.name  : Test PlayerMemManage FindFrontGroundPlayerFromVec API
 * @tc.number: PlayerMemManage_GetInstance_001
 * @tc.desc  : Test PlayerMemManage GetInstance interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_GetInstance_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);
    PlayerMemManage &test = PlayerMemManage::GetInstance();
    EXPECT_NE(test.isParsed_, playerServerMem_->isParsed_);
}

/**
 * @tc.name  : Test PlayerMemManage FindBackGroundPlayerFromVec API
 * @tc.number: PlayerMemManage_FindBackGroundPlayerFromVec_001
 * @tc.desc  : Test PlayerMemManage FindBackGroundPlayerFromVec interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_FindBackGroundPlayerFromVec_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_BACK_GROUND);
    testcall2.signAddr = nullptr;
    appPlayerInfo.memRecallStructVec.push_back(testcall1);
    appPlayerInfo.memRecallStructVec.push_back(testcall2);
    std::chrono::seconds duration(200);
    appPlayerInfo.appEnterFrontTime = (std::chrono::steady_clock::now() + duration);

    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);

    playerServerMem_->FindBackGroundPlayerFromVec(appPlayerInfo);
    EXPECT_NE(playerServerMem_, nullptr);
}

/**
 * @tc.name  : Test PlayerMemManage FindFrontGroundPlayerFromVec API
 * @tc.number: PlayerMemManage_FindFrontGroundPlayerFromVec_001
 * @tc.desc  : Test PlayerMemManage FindFrontGroundPlayerFromVec interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_FindFrontGroundPlayerFromVec_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_FRONT_GROUND);
    appPlayerInfo.memRecallStructVec.push_back(testcall1);
    appPlayerInfo.memRecallStructVec.push_back(testcall2);
    std::chrono::seconds duration(200);
    appPlayerInfo.appEnterFrontTime = (std::chrono::steady_clock::now() + duration);

    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);

    playerServerMem_->FindFrontGroundPlayerFromVec(appPlayerInfo);
    EXPECT_NE(appPlayerInfo.appEnterFrontTime, std::chrono::steady_clock::now());
}

/**
 * @tc.name  : Test PlayerMemManage FindProbeTaskPlayer API
 * @tc.number: PlayerMemManage_FindProbeTaskPlayer_001
 * @tc.desc  : Test PlayerMemManage FindProbeTaskPlayer interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_FindProbeTaskPlayer_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_FRONT_GROUND);
    appPlayerInfo.memRecallStructVec.push_back(testcall1);
    appPlayerInfo.memRecallStructVec.push_back(testcall2);
    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    PlayerMemManage::PidPlayersInfo testinfo2;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_BACK_GROUND);
    testinfo2.emplace(2, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);
    playerServerMem_->playerManage_.emplace(2, testinfo2);
    playerServerMem_->FindProbeTaskPlayer();
    EXPECT_NE(appPlayerInfo.appEnterFrontTime, std::chrono::steady_clock::now());
}

/**
 * @tc.name  : Test PlayerMemManage Init API
 * @tc.number: PlayerMemManage_Init_001
 * @tc.desc  : Test PlayerMemManage Init interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_Init_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    playerServerMem_->isParsed_ = true;
    playerServerMem_->isAppStateListenerRemoteDied_ = true;
    bool ret = false;

    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);

    ret = playerServerMem_->Init();
    EXPECT_EQ(ret, true);
}

/**
 * @tc.name  : Test PlayerMemManage HandleForceReclaim API
 * @tc.number: PlayerMemManage_HandleForceReclaim_001
 * @tc.desc  : Test PlayerMemManage HandleForceReclaim interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_HandleForceReclaim_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    int32_t uid = 2;
    int32_t pid = 1;
    int32_t ret = -10;
    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_FRONT_GROUND);
    appPlayerInfo.memRecallStructVec.push_back(testcall1);
    appPlayerInfo.memRecallStructVec.push_back(testcall2);
    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    PlayerMemManage::PidPlayersInfo testinfo2;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_BACK_GROUND);
    testinfo2.emplace(2, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);
    playerServerMem_->playerManage_.emplace(2, testinfo2);
    ret = playerServerMem_->HandleForceReclaim(3, pid);
    EXPECT_EQ(ret, 0);
    ret = playerServerMem_->HandleForceReclaim(uid, 3);
    EXPECT_EQ(ret, 0);
    ret = playerServerMem_->HandleForceReclaim(uid, pid);
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test PlayerMemManage HandleForceReclaim API
 * @tc.number: PlayerMemManage_HandleForceReclaim_002
 * @tc.desc  : Test PlayerMemManage HandleForceReclaim interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_HandleForceReclaim_002, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    int32_t ret = -10;
    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_BACK_GROUND);
    appPlayerInfo.memRecallStructVec.push_back(testcall1);
    appPlayerInfo.memRecallStructVec.push_back(testcall2);
    PlayerMemManage::PidPlayersInfo testinfo2;
    testinfo2.emplace(2, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(2, testinfo2);
    ret = playerServerMem_->HandleForceReclaim(2, 2);
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test PlayerMemManage HandleOnTrimLevelLow API
 * @tc.number: PlayerMemManage_HandleOnTrimLevelLow_001
 * @tc.desc  : Test PlayerMemManage HandleOnTrimLevelLow interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_HandleOnTrimLevelLow_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_FRONT_GROUND);
    appPlayerInfo.memRecallStructVec.push_back(testcall1);
    appPlayerInfo.memRecallStructVec.push_back(testcall2);
    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    PlayerMemManage::PidPlayersInfo testinfo2;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_BACK_GROUND);
    testinfo2.emplace(2, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);
    playerServerMem_->playerManage_.emplace(2, testinfo2);
    playerServerMem_->HandleOnTrimLevelLow();
    EXPECT_EQ(playerServerMem_->isParsed_, false);
}

/**
 * @tc.name  : Test PlayerMemManage HandleOnTrim API
 * @tc.number: PlayerMemManage_HandleOnTrim_001
 * @tc.desc  : Test PlayerMemManage HandleOnTrim interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_HandleOnTrim_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    int32_t ret = -10;
    ::OHOS::Memory::SystemMemoryLevel testlevel = ::OHOS::Memory::SystemMemoryLevel::MEMORY_LEVEL_MODERATE;

    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);

    ret = playerServerMem_->HandleOnTrim(testlevel);
    EXPECT_EQ(ret, 0);
    ret = playerServerMem_->HandleOnTrim(::OHOS::Memory::SystemMemoryLevel::MEMORY_LEVEL_LOW);
    EXPECT_EQ(ret, 0);
    ret = playerServerMem_->HandleOnTrim(::OHOS::Memory::SystemMemoryLevel::MEMORY_LEVEL_CRITICAL);
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test PlayerMemManage RecordAppState API
 * @tc.number: PlayerMemManage_RecordAppState_001
 * @tc.desc  : Test PlayerMemManage RecordAppState interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_RecordAppState_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    int32_t ret = -10;
    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    appPlayerInfo.appState = static_cast<int32_t>(AppState::APP_STATE_BACK_GROUND);
    appPlayerInfo.memRecallStructVec.push_back(testcall1);
    appPlayerInfo.memRecallStructVec.push_back(testcall2);
    PlayerMemManage::PidPlayersInfo testinfo2;
    testinfo2.emplace(2, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(2, testinfo2);
    ret = playerServerMem_->RecordAppState(3, 3, 3);
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name  : Test PlayerMemManage HandleOnConnected API
 * @tc.number: PlayerMemManage_HandleOnConnected_001
 * @tc.desc  : Test PlayerMemManage HandleOnConnected interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_HandleOnConnected_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    playerServerMem_->isAppStateListenerRemoteDied_ = true;
    playerServerMem_->HandleOnConnected();
    EXPECT_EQ(playerServerMem_->isAppStateListenerRemoteDied_, false);
    EXPECT_EQ(playerServerMem_->isAppStateListenerConnected_, true);
}

/**
 * @tc.name  : Test PlayerMemManage WritePurgeableEvent API
 * @tc.number: PlayerMemManage_WritePurgeableEvent_001
 * @tc.desc  : Test PlayerMemManage WritePurgeableEvent interface
 */
HWTEST_F(PlayerMemManageUnitTest, PlayerMemManage_WritePurgeableEvent_001, TestSize.Level0)
{
    ASSERT_NE(nullptr, playerServerMem_);
    playerServerMem_->isParsed_ = true;

    PlayerMemManage::AppPlayerInfo appPlayerInfo;
    PlayerMemManage::PidPlayersInfo testinfo1;
    testinfo1.emplace(1, appPlayerInfo);
    playerServerMem_->playerManage_.emplace(1, testinfo1);

    playerServerMem_->WritePurgeableEvent(-10, -10);
    EXPECT_EQ(playerServerMem_->isAppStateListenerRemoteDied_, false);
}
} // namespace Media
} // namespace OHOS