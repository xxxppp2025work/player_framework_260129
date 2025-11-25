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
#include "avmediasource_loading_request_unit_test.h"
#include "native_player_magic.h"
#include "native_mfmagic.h"
#include "gtest/gtest.h"
#include "media_errors.h"

using namespace std;
using namespace OHOS;
using namespace OHOS::Media;
using namespace testing::ext;

void NativeAVMediaSourceLoadingRequestUnitTest::SetUpTestCase(void) {}

void NativeAVMediaSourceLoadingRequestUnitTest::TearDownTestCase(void) {}

void NativeAVMediaSourceLoadingRequestUnitTest::SetUp(void) {}

void NativeAVMediaSourceLoadingRequestUnitTest::TearDown(void) {}

/**
 * @tc.name: AVMediaSourceLoadingRequest_GetUrl_001
 * @tc.desc: Test get url from loading request
 * @tc.type: FUNC
 */
HWTEST_F(NativeAVMediaSourceLoadingRequestUnitTest, AVMediaSourceLoadingRequest_GetUrl_001, TestSize.Level1)
{
    std::string testUrl = "http://example.com/test.m3u8";
    std::map<std::string, std::string> header = {
        {"User-Agent", "TestAgent"},
        {"Accept", "*/*"}
    };
    auto request = std::make_shared<LoadingRequestMock>(testUrl, header);
    auto* requestObj = new MediaSourceLoadingRequestObject(request);
    OH_AVMediaSourceLoadingRequest* ndkRequest = reinterpret_cast<OH_AVMediaSourceLoadingRequest*>(requestObj);
    ASSERT_NE(ndkRequest, nullptr);
    const char* url = OH_AVMediaSourceLoadingRequest_GetUrl(ndkRequest);
    ASSERT_NE(url, nullptr);
    ASSERT_STREQ(url, testUrl.c_str());
}

/**
 * @tc.name: AVMediaSourceLoadingRequest_GetUrl_002
 * @tc.desc: Test get url from loading request with invalid parameter
 * @tc.type: FUNC
 */
HWTEST_F(NativeAVMediaSourceLoadingRequestUnitTest, AVMediaSourceLoadingRequest_GetUrl_002, TestSize.Level1)
{
    const char* url = OH_AVMediaSourceLoadingRequest_GetUrl(nullptr);
    ASSERT_EQ(url, nullptr);
}

/**
 * @tc.name: AVMediaSourceLoadingRequest_GetHttpHeader_001
 * @tc.desc: Test get header from loading request
 * @tc.type: FUNC
 */
HWTEST_F(NativeAVMediaSourceLoadingRequestUnitTest, AVMediaSourceLoadingRequest_GetHttpHeader_001, TestSize.Level1)
{
    std::string testUrl = "http://example.com/test.m3u8";
    std::map<std::string, std::string> header = {
        {"User-Agent", "TestAgent"},
        {"Accept", "*/*"}
    };
    auto request = std::make_shared<LoadingRequestMock>(testUrl, header);
    auto* requestObj = new MediaSourceLoadingRequestObject(request);
    OH_AVMediaSourceLoadingRequest* ndkRequest = reinterpret_cast<OH_AVMediaSourceLoadingRequest*>(requestObj);
    ASSERT_NE(ndkRequest, nullptr);
    OH_AVHttpHeader* ndkHeader = OH_AVMediaSourceLoadingRequest_GetHttpHeader(ndkRequest);
    ASSERT_NE(ndkHeader, nullptr);
    int32_t count = 0;
    OH_AVHttpHeader_GetCount(ndkHeader, &count);
    ASSERT_EQ(count, static_cast<int32_t>(header.size()));
    for (int32_t i = 0; i < count; ++i) {
        char* key = nullptr;
        char* value = nullptr;
        OH_AVHttpHeader_GetRecord(ndkHeader, i, &key, &value);
        ASSERT_NE(key, nullptr);
        ASSERT_NE(value, nullptr);
        auto it = header.find(std::string(key));
        ASSERT_NE(it, header.end());
        ASSERT_STREQ(it->second.c_str(), value);
        free(key);
        free(value);
    }
    auto ret = OH_AVHttpHeader_Destroy(ndkHeader);
    ASSERT_EQ(ret, AV_ERR_OK);
}

/**
 * @tc.name: AVMediaSourceLoadingRequest_GetHttpHeader_002
 * @tc.desc: Test get header from loading request with invalid parameter
 * @tc.type: FUNC
 */
HWTEST_F(NativeAVMediaSourceLoadingRequestUnitTest, AVMediaSourceLoadingRequest_GetHttpHeader_002, TestSize.Level1)
{
    OH_AVHttpHeader* ndkHeader = OH_AVMediaSourceLoadingRequest_GetHttpHeader(nullptr);
    ASSERT_EQ(ndkHeader, nullptr);
}

/**
 * @tc.name: AVMediaSourceLoadingRequest_RespondData_001
 * @tc.desc: Test respond data
 * @tc.type: FUNC
 */
HWTEST_F(NativeAVMediaSourceLoadingRequestUnitTest, OH_AVMediaSourceLoadingRequest_RespondData_001, TestSize.Level1)
{
    std::string testUrl = "http://example.com/test.m3u8";
    std::map<std::string, std::string> header = {
        {"User-Agent", "TestAgent"},
        {"Accept", "*/*"}
    };
    auto request = std::make_shared<LoadingRequestMock>(testUrl, header);
    auto* requestObj = new MediaSourceLoadingRequestObject(request);
    OH_AVMediaSourceLoadingRequest* ndkRequest = reinterpret_cast<OH_AVMediaSourceLoadingRequest*>(requestObj);
    ASSERT_NE(ndkRequest, nullptr);
    int64_t uuid = 12345;
    int64_t offset = 0;
    uint8_t testData[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    uint64_t dataSize = sizeof(testData);
    int32_t ret = OH_AVMediaSourceLoadingRequest_RespondData(ndkRequest, uuid, offset, testData, dataSize);
    ASSERT_EQ(ret, AV_ERR_OK);
}

/**
 * @tc.name: AVMediaSourceLoadingRequest_RespondData_002
 * @tc.desc: Test respond data with invalid parameter
 * @tc.type: FUNC
 */
HWTEST_F(NativeAVMediaSourceLoadingRequestUnitTest, AVMediaSourceLoadingRequest_RespondData_002, TestSize.Level1)
{
    int32_t ret = OH_AVMediaSourceLoadingRequest_RespondData(nullptr, 12345, 0, nullptr, 0);
    ASSERT_EQ(ret, AV_ERR_INVALID_VAL);
}

/**
 * @tc.name: AVMediaSourceLoadingRequest_RespondHeader_001
 * @tc.desc: Test respond header
 * @tc.type: FUNC
 */
HWTEST_F(NativeAVMediaSourceLoadingRequestUnitTest, AVMediaSourceLoadingRequest_RespondHeader_001, TestSize.Level1)
{
    std::string testUrl = "http://example.com/test.m3u8";
    std::map<std::string, std::string> header = {
        {"User-Agent", "TestAgent"},
        {"Accept", "*/*"}
    };
    auto request = std::make_shared<LoadingRequestMock>(testUrl, header);
    request->respondHeaderCalled = false;
    auto* requestObj = new MediaSourceLoadingRequestObject(request);
    OH_AVMediaSourceLoadingRequest* ndkRequest = reinterpret_cast<OH_AVMediaSourceLoadingRequest*>(requestObj);
    ASSERT_NE(ndkRequest, nullptr);
    int64_t uuid = 12345;
    std::map<std::string, std::string> responseHeader = {
        {"Content-Type", "application/vnd.apple.mpegurl"},
        {"Content-Length", "1024"}
    };
    std::string redirectUrl = "http://example.com/redirect.m3u8";
    OH_AVHttpHeader* ndkResponseHeader = OH_AVHttpHeader_Create();
    ASSERT_NE(ndkResponseHeader, nullptr);
    OH_AVHttpHeader_AddRecord(ndkResponseHeader, "Content-Type", "application/vnd.apple.mpegurl");
    OH_AVHttpHeader_AddRecord(ndkResponseHeader, "Content-Length", "1024");
    OH_AVMediaSourceLoadingRequest_RespondHeader(ndkRequest, uuid, ndkResponseHeader, redirectUrl.c_str());
    ASSERT_TRUE(request->respondHeaderCalled);
    auto ret = OH_AVHttpHeader_Destroy(ndkResponseHeader);
    ASSERT_EQ(ret, AV_ERR_OK);
}

/**
 * @tc.name: AVMediaSourceLoadingRequest_FinishLoading_001
 * @tc.desc: Test finish loading
 * @tc.type: FUNC
 */
HWTEST_F(NativeAVMediaSourceLoadingRequestUnitTest, AVMediaSourceLoadingRequest_FinishLoading_001, TestSize.Level1)
{
    std::string testUrl = "http://example.com/test.m3u8";
    std::map<std::string, std::string> header = {
        {"User-Agent", "TestAgent"},
        {"Accept", "*/*"}
    };
    auto request = std::make_shared<LoadingRequestMock>(testUrl, header);
    request->finishLoadingCalled = false;
    auto* requestObj = new MediaSourceLoadingRequestObject(request);
    OH_AVMediaSourceLoadingRequest* ndkRequest = reinterpret_cast<OH_AVMediaSourceLoadingRequest*>(requestObj);
    ASSERT_NE(ndkRequest, nullptr);
    int64_t uuid = 12345;
    AVLoadingRequestError requestedError = AVLoadingRequestError::AV_LOADING_ERROR_SUCCESS;
    OH_AVMediaSourceLoadingRequest_FinishLoading(ndkRequest, uuid, requestedError);
    ASSERT_TRUE(request->finishLoadingCalled);
}
