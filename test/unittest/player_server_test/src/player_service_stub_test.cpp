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

#include "player_service_stub_test.h"
#include "media_errors.h"

namespace OHOS {
namespace Media {
using namespace std;
using namespace testing::ext;
uint32_t MAX_MAP_SIZE = 100;
void PlayerServiceStubTest::SetUpTestCase(void)
{
}

void PlayerServiceStubTest::TearDownTestCase(void)
{
}

void PlayerServiceStubTest::SetUp(void)
{
    playerServiceStub_ = PlayerServiceStub::Create();
    EXPECT_NE(playerServiceStub_, nullptr);
}

void PlayerServiceStubTest::TearDown(void)
{
}

/**
 * @tc.name  : DoIpcRecovery
 * @tc.number: DoIpcRecovery
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubTest, DoIpcRecovery, TestSize.Level1)
{
    bool fromMonitor = false;
    auto ret = playerServiceStub_->DoIpcRecovery(fromMonitor);
    EXPECT_EQ(ret, MSERR_OK);
    fromMonitor = true;
    ret = playerServiceStub_->DoIpcRecovery(fromMonitor);
    EXPECT_EQ(ret, MSERR_OK);
}

/**
 * @tc.name  : Init
 * @tc.number: Init
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubTest, Init, TestSize.Level1)
{
    playerServiceStub_->Init();
    EXPECT_NE(playerServiceStub_->playerServer_, nullptr);
    auto ret = playerServiceStub_->Init();
    EXPECT_EQ(ret, MSERR_OK);
}

/**
 * @tc.name  : DestroyStub
 * @tc.number: DestroyStub
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubTest, DestroyStub, TestSize.Level1)
{
    playerServiceStub_->playerServer_ = nullptr;
    auto ret = playerServiceStub_->DestroyStub();
    EXPECT_EQ(ret, MSERR_OK);
}

/**
 * @tc.name  : SetMediaSource_MapSizeExceedLimit
 * @tc.number: SetMediaSource_MapSizeExceedLimit
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubTest, SetMediaSource_MapSizeExceedLimit, TestSize.Level1)
{
    MessageParcel data;
    MessageParcel reply;
    std::string url = "test_url";
    data.WriteString(url);
    uint32_t mapSize = MAX_MAP_SIZE;
    data.WriteUint32(mapSize);

    int32_t ret = playerServiceStub_->SetMediaSource(data, reply);
    EXPECT_EQ(ret, MSERR_INVALID_OPERATION);
}

/**
 * @tc.name  : OnRemoteRequest
 * @tc.number: OnRemoteRequest
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubTest, OnRemoteRequest, TestSize.Level1)
{
    playerServiceStub_->FillPlayerFuncPart1();
    playerServiceStub_->FillPlayerFuncPart2();
    playerServiceStub_->FillPlayerFuncPart3();
    MessageParcel data;
    MessageParcel reply;
    uint32_t code = 100;
    MessageOption option;
    data.WriteInterfaceToken(PlayerServiceStub::GetDescriptor());
    IPCObjectStub objectStub;
    auto ret = playerServiceStub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(ret, objectStub.OnRemoteRequest(code, data, reply, option));
}

/**
 * @tc.name  : OnRemoteRequest_NullMemberFunc
 * @tc.number: OnRemoteRequest_NullMemberFunc
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubTest, OnRemoteRequest_NullMemberFunc, TestSize.Level1)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    uint32_t code = IStandardPlayerService::SET_LISTENER_OBJ;
    data.WriteInterfaceToken(PlayerServiceStub::GetDescriptor());

    playerServiceStub_->playerFuncs_[code] = { "Player::SetListenerObject", nullptr };

    int result = playerServiceStub_->OnRemoteRequest(code, data, reply, option);
    IPCObjectStub ipcObjectStub;
    EXPECT_EQ(result, ipcObjectStub.OnRemoteRequest(code, data, reply, option));
}
}
}