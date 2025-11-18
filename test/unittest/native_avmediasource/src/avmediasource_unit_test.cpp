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
#include "avmedia_source.h"
#include "avmedia_source_base.h"
#include "avmediasource_unit_test.h"
#include "native_player_magic.h"
#include "native_mfmagic.h"
#include "gtest/gtest.h"
#include "media_errors.h"

using namespace std;
using namespace OHOS;
using namespace OHOS::Media;
using namespace testing::ext;

void NativeMediaSourceUnitTest::SetUpTestCase(void) {}

void NativeMediaSourceUnitTest::TearDownTestCase(void) {}

void NativeMediaSourceUnitTest::SetUp(void) {}

void NativeMediaSourceUnitTest::TearDown(void) {}

/**
 * @tc.name: AVMediaSource_SetMimeType_0100
 * @tc.desc: Test set mime type
 * @tc.type: FUNC
 */
HWTEST_F(NativeMediaSourceUnitTest, AVMediaSource_SetMimeType_0100, Level2)
{
    const char* url = "http://example.com/video.mp4";
    OH_AVHttpHeader* header = OH_AVHttpHeader_Create();
    ASSERT_NE(header, nullptr);
    OH_AVMediaSource* mediasource = OH_AVMediaSource_CreateWithUrl(url, header);
    ASSERT_NE(mediasource, nullptr);
    const char* mimeType = "video/mp4";
    int32_t ret = OH_AVMediaSource_SetMimeType(mediasource, const_cast<char*>(mimeType));
    ASSERT_EQ(AV_ERR_OK, ret);
}

/**
 * @tc.name: AVMediaSource_SetMimeType_0200
 * @tc.desc: Test set mime type with invalid parameter
 * @tc.type: FUNC
 */
HWTEST_F(NativeMediaSourceUnitTest, AVMediaSource_SetMimeType_0200, Level2)
{
    const char* mimeType = "video/mp4";
    int32_t ret = OH_AVMediaSource_SetMimeType(nullptr, const_cast<char*>(mimeType));
    ASSERT_EQ(AV_ERR_INVALID_VAL, ret);
}

/**
 * @tc.name: AVMediaSource_SetMimeType_0300
 * @tc.desc: Test set mime type with empty mime type
 * @tc.type: FUNC
 */
HWTEST_F(NativeMediaSourceUnitTest, AVMediaSource_SetMimeType_0300, Level2)
{
    const char* url = "http://example.com/video.mp4";
    OH_AVHttpHeader* header = OH_AVHttpHeader_Create();
    ASSERT_NE(header, nullptr);
    OH_AVMediaSource* mediasource = OH_AVMediaSource_CreateWithUrl(url, header);
    ASSERT_NE(mediasource, nullptr);
    int32_t ret = OH_AVMediaSource_SetMimeType(mediasource, nullptr);
    ASSERT_EQ(AV_ERR_INVALID_VAL, ret);
}

/**
 * @tc.name: AVMediaSource_CreateWithUrl_0100
 * @tc.desc: Test create mediasource with url
 * @tc.type: FUNC
 */
HWTEST_F(NativeMediaSourceUnitTest, AVMediaSource_CreateWithUrl_0100, Level2)
{
    const char* url = "http://example.com/video.mp4";
    OH_AVHttpHeader* header = OH_AVHttpHeader_Create();
    OH_AVMediaSource* mediasource = OH_AVMediaSource_CreateWithUrl(url, header);
    ASSERT_NE(mediasource, nullptr);
    OH_AVHttpHeader_Destroy(header);
}

/**
 * @tc.name: AVMediaSource_CreateWithUrl_0200
 * @tc.desc: Test create mediasource with url with invalid parameter
 * @tc.type: FUNC
 */
HWTEST_F(NativeMediaSourceUnitTest, AVMediaSource_CreateWithUrl_0200, Level2)
{
    const char* url = "http://example.com/video.mp4";
    OH_AVMediaSource* mediasource = OH_AVMediaSource_CreateWithUrl(url, nullptr);
    ASSERT_EQ(mediasource, nullptr);
}

/**
 * @tc.name: AVMediaSource_CreateWithUrl_0300
 * @tc.desc: Test create mediasource with empty url
 * @tc.type: FUNC
 */
HWTEST_F(NativeMediaSourceUnitTest, AVMediaSource_CreateWithUrl_0300, Level2)
{
    OH_AVHttpHeader* header = OH_AVHttpHeader_Create();
    OH_AVMediaSource* mediasource = OH_AVMediaSource_CreateWithUrl(nullptr, header);
    ASSERT_EQ(mediasource, nullptr);
    OH_AVHttpHeader_Destroy(header);
}

/**
 * @tc.name: AVHttpHeader_Basic_0100
 * @tc.desc: Test create, add record, get count, get record and destroy of AVHttpHeader
 * @tc.type: FUNC
 */
HWTEST_F(NativeMediaSourceUnitTest, AVHttpHeader_Basic_0100, Level2)
{
    OH_AVHttpHeader* header = OH_AVHttpHeader_Create();
    ASSERT_NE(header, nullptr);

    int32_t ret = OH_AVHttpHeader_AddRecord(header, "User-Agent", "TestAgent");
    ASSERT_EQ(ret, AV_ERR_OK);

    int count = 0;
    ret = OH_AVHttpHeader_GetCount(header, &count);
    ASSERT_EQ(ret, AV_ERR_OK);
    ASSERT_EQ(count, 1);

    char* key = nullptr;
    char* value = nullptr;
    ret = OH_AVHttpHeader_GetRecord(header, 0, &key, &value);
    ASSERT_EQ(ret, AV_ERR_OK);
    ASSERT_STREQ(key, "User-Agent");
    ASSERT_STREQ(value, "TestAgent");
    free(key);
    free(value);

    ret = OH_AVHttpHeader_Destroy(header);
    ASSERT_EQ(ret, AV_ERR_OK);
}

/**
 * @tc.name  : Test SetMediaSource API
 * @tc.number: Player_SetMediaSource_001
 * @tc.desc  : Test Player SetMediaSource
 */
HWTEST_F(NativeMediaSourceUnitTest, Player_SetMediaSource_001, TestSize.Level1)
{
    const char* url = "http://example.com/video.mp4";
    OH_AVHttpHeader* header = OH_AVHttpHeader_Create();
    ASSERT_NE(header, nullptr);
    OH_AVMediaSource* mediasource = OH_AVMediaSource_CreateWithUrl(url, header);
    ASSERT_NE(mediasource, nullptr);
    
    void* player = NativeAVPlayerFactory::CreateAVPlayer();
    ASSERT_NE(player, nullptr);
    int ret = NativeAVPlayerFactory::SetMediaSource(player, mediasource);
    ASSERT_EQ(ret, MSERR_OK);
    OH_AVHttpHeader_Destroy(header);
}