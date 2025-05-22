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
 * @tc.name  : Test ResetMemmgrForMemManageRecall
 * @tc.number: ResetMemmgrForMemManageRecall_001
 * @tc.desc  : Test ResetMemmgrForMemManageRecall interface
 */
HWTEST_F(PlayerServiceStubMemTest, ResetMemmgrForMemManageRecall_001, TestSize.Level1)
{
    playerServiceStubMem_->playerServer_ = nullptr;
    playerServiceStubMem_->ResetMemmgrForMemManageRecall();
    EXPECT_EQ(playerServiceStubMem_->playerServer_, nullptr);
}

/**
 * @tc.name  : Test RecoverByMemManageRecall
 * @tc.number: RecoverByMemManageRecall_001
 * @tc.desc  : Test RecoverByMemManageRecall interface
 */
HWTEST_F(PlayerServiceStubMemTest, RecoverByMemManageRecall_001, TestSize.Level1)
{
    playerServiceStubMem_->playerServer_ = nullptr;
    playerServiceStubMem_->RecoverByMemManageRecall();
    EXPECT_EQ(playerServiceStubMem_->playerServer_, nullptr);
}
}
}
