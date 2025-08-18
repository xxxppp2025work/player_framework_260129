/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#ifndef PLAYER_UNIT_TEST_H
#define PLAYER_UNIT_TEST_H

#include "gtest/gtest.h"
#include "player_mock.h"
#include "window.h"

namespace OHOS {
namespace Media {
class PlayerUnitTest : public testing::Test {
public:
    // SetUpTestCase: Called before all test cases
    static void SetUpTestCase(void);
    // TearDownTestCase: Called after all test case
    static void TearDownTestCase(void);
    // SetUp: Called before each test cases
    void SetUp(void);
    // TearDown: Called after each test cases
    void TearDown(void);

    int32_t SetSeiMessageCbStatus(bool status, const std::vector<int32_t> &payloadTypes);
    int32_t SetSuperResolution(bool enabled);
    int32_t SetVideoWindowSize(int32_t width, int32_t height);
    int32_t EnableReportMediaProgress(bool enable);
    int32_t EnableReportAudioInterrupt(bool enable);
protected:
    std::shared_ptr<PlayerMock> player_ = nullptr;
    std::shared_ptr<PlayerCallbackTest> callback_ = nullptr;
    std::unique_ptr<IPlayerEngine> playerEngine_ = nullptr;
    std::atomic<PlayerStates> lastOpStatus_ = PLAYER_IDLE;
    std::shared_ptr<PlayerCallback> playerCb_ = nullptr;
    void PlayFunTest(const std::string &protocol = PlayerTestParam::LOCAL_PLAY);
    void NoRunPlayFunTest(const std::string &protocol = PlayerTestParam::LOCAL_PLAY);
    void GetSetParaFunTest();
    void MediaServiceErrCodeTest(MediaServiceErrCode code);
    void MediaServiceExtErrCodeAPI9Test(MediaServiceExtErrCodeAPI9 code);
private:
    bool seiMessageCbStatus_ = false;
    bool enableReportMediaProgress_ = false;
    bool enableReportAudioInterrupt_ = false;
};
} // namespace Media
} // namespace OHOS

#endif