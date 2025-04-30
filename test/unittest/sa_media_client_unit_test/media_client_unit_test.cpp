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

#include "media_client_unit_test.h"
#include "avmetadatahelper_client.h"
#include "i_standard_avmetadatahelper_service.h"
#include "player_client.h"
#include "i_avmetadatahelper_service.h"
#include "i_standard_recorder_profiles_service.h"

namespace OHOS {
namespace Media {
using namespace std;
using namespace testing::ext;


void MediaClientUnitTest::SetUpTestCase(void)
{
}

void MediaClientUnitTest::TearDownTestCase(void)
{
}

void MediaClientUnitTest::SetUp(void)
{
}

void MediaClientUnitTest::TearDown(void)
{
}

/**
 * @tc.name  : Test PlayerMemManage AVPlayerServerDied API
 * @tc.number: MediaClientUnitTest_AVPlayerServerDied_test_001
 * @tc.desc  : Test PlayerMemManage AVPlayerServerDied interface
 */
HWTEST_F(MediaClientUnitTest, MediaClientUnitTest_AVPlayerServerDied_test_001, TestSize.Level0)
{
    std::shared_ptr<MediaClient> testptr = std::make_shared<MediaClient>();
    ASSERT_NE(testptr, nullptr);
    sptr<IStandardPlayerService> ipcProxy1;
    std::shared_ptr<IPlayerService> ptr1 = std::make_shared<PlayerClient>(ipcProxy1);
    sptr<IStandardAVMetadataHelperService> ipcProxy;
    std::shared_ptr<IAVMetadataHelperService> ptr2 = std::make_shared<AVMetadataHelperClient>(ipcProxy);
#define SUPPORT_PLAYER
#define SUPPORT_METADATA
    testptr->playerClientList_.push_back(ptr1);
    testptr->avMetadataHelperClientList_.push_back(ptr2);
    testptr->AVPlayerServerDied();
    EXPECT_EQ(testptr->playerClientList_.empty(), false);
#undef SUPPORT_PLAYER
#undef SUPPORT_METADATA
}

/**
 * @tc.name  : Test PlayerMemManage DoMediaServerDied API
 * @tc.number: MediaClientUnitTest_DoMediaServerDied_test_001
 * @tc.desc  : Test PlayerMemManage DoMediaServerDied interface
 */
HWTEST_F(MediaClientUnitTest, MediaClientUnitTest_DoMediaServerDied_test_001, TestSize.Level0)
{
#define SUPPORT_RECORDER
#define SUPPORT_SCREEN_CAPTURE
    std::shared_ptr<MediaClient> testptr = std::make_shared<MediaClient>();
    ASSERT_NE(testptr, nullptr);
    sptr<IStandardRecorderService> sptrTest1;
    sptr<IStandardRecorderProfilesService> sptrTest2;
    sptr<IStandardScreenCaptureService> sptrTest3;
    sptr<IStandardScreenCaptureMonitorService> sptrTest4;
    sptr<IStandardScreenCaptureController> sptrTest5;
    std::shared_ptr<IRecorderService> ptr1 = std::make_shared<RecorderClient>(sptrTest1);
    std::shared_ptr<IRecorderProfilesService> ptr2 = std::make_shared<RecorderProfilesClient>(sptrTest2);
    std::shared_ptr<IScreenCaptureService> ptr3 = std::make_shared<ScreenCaptureClient>(sptrTest3);
    std::shared_ptr<IScreenCaptureMonitorService> ptr4 = std::make_shared<ScreenCaptureMonitorClient>(sptrTest4);
    std::shared_ptr<IScreenCaptureController> ptr5 = std::make_shared<ScreenCaptureControllerClient>(sptrTest5);
    testptr->recorderClientList_.push_back(ptr1);
    testptr->recorderProfilesClientList_.push_back(ptr2);
    testptr->screenCaptureClientList_.push_back(ptr3);
    testptr->screenCaptureMonitorClientList_.push_back(ptr4);
    testptr->screenCaptureControllerList_.push_back(ptr5);
    testptr->DoMediaServerDied();
    EXPECT_EQ(testptr->playerClientList_.empty(), false);
#undef SUPPORT_RECORDER
#undef SUPPORT_SCREEN_CAPTURE
}
} // namespace Media
} // namespace OHOS