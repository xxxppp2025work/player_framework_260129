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

#include "player_service_stub_mem_test.h"
#include "media_errors.h"
#include "hiplayer_impl.h"

namespace OHOS {
namespace Media {
using namespace std;
using namespace testing::ext;

void PlayerServiceStubMemTest::SetUpTestCase(void)
{
}

void PlayerServiceStubMemTest::TearDownTestCase(void)
{
}

void PlayerServiceStubMemTest::SetUp(void)
{
    playerServiceStubMem_ = new(std::nothrow) PlayerServiceStubMem();
}

void PlayerServiceStubMemTest::TearDown(void)
{
}

/**
 * @tc.name  : ResetFrontGroundForMemManageRecall
 * @tc.number: ResetFrontGroundForMemManageRecall
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubMemTest, ResetFrontGroundForMemManageRecall, TestSize.Level1)
{
    EXPECT_EQ(playerServiceStubMem_->playerServer_, nullptr);
    playerServiceStubMem_->ResetFrontGroundForMemManageRecall();
    playerServiceStubMem_->Init();
    EXPECT_NE(playerServiceStubMem_->playerServer_, nullptr);
    playerServiceStubMem_->Init();
    playerServiceStubMem_->ResetFrontGroundForMemManageRecall();
}

/**
 * @tc.name  : ResetBackGroundForMemManageRecall
 * @tc.number: ResetBackGroundForMemManageRecall
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubMemTest, ResetBackGroundForMemManageRecall, TestSize.Level1)
{
    playerServiceStubMem_->Init();
    EXPECT_NE(playerServiceStubMem_->playerServer_, nullptr);
    playerServiceStubMem_->ResetBackGroundForMemManageRecall();
    playerServiceStubMem_->playerServer_ = nullptr;
    playerServiceStubMem_->ResetBackGroundForMemManageRecall();
    EXPECT_EQ(playerServiceStubMem_->playerServer_, nullptr);
}

/**
 * @tc.name  : ResetMemmgrForMemManageRecall
 * @tc.number: ResetMemmgrForMemManageRecall
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubMemTest, ResetMemmgrForMemManageRecall, TestSize.Level1)
{
    playerServiceStubMem_->playerServer_ = nullptr;
    playerServiceStubMem_->ResetMemmgrForMemManageRecall();
    EXPECT_EQ(playerServiceStubMem_->playerServer_, nullptr);
}

/**
 * @tc.name  : RecoverByMemManageRecall
 * @tc.number: RecoverByMemManageRecall
 * @tc.desc  : FUNC
 */
HWTEST_F(PlayerServiceStubMemTest, RecoverByMemManageRecall, TestSize.Level1)
{
    playerServiceStubMem_->playerServer_ = nullptr;
    playerServiceStubMem_->RecoverByMemManageRecall();
    EXPECT_EQ(playerServiceStubMem_->playerServer_, nullptr);
}
}
}