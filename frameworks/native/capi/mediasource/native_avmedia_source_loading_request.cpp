/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#include <map>
#include <string>

#include "media_log.h"
#include "media_errors.h"
#include "native_averrors.h"
#include "native_mfmagic.h"
#include "native_player_magic.h"
#include "native_averrors.h"
#include "native_window.h"
#include "avmedia_source_loading_request.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_PLAYER, "NativeAVMediaSourceLoadingRequest" };
}

using namespace OHOS;
using namespace OHOS::Media;

const char *OH_AVMediaSourceLoadingRequest_GetUrl(OH_AVMediaSourceLoadingRequest *request)
{
    CHECK_AND_RETURN_RET_LOG(request != nullptr, nullptr, "input request is nullptr!");
    MediaSourceLoadingRequestObject* requestObj = reinterpret_cast<MediaSourceLoadingRequestObject*>(request);
    CHECK_AND_RETURN_RET_LOG(requestObj->request_ != nullptr, nullptr, "request is null");
    std::string url = requestObj->request_->GetUrl();
    char* urlCopy = static_cast<char*>(malloc(url.size() + 1));
    CHECK_AND_RETURN_RET_LOG(urlCopy != nullptr, nullptr, "malloc failed");
    memcpy_s(urlCopy, url.size() + 1, url.c_str.size() + 1);
    return urlCopy;
}

OH_AVHttpHeader *OH_AVMediaSourceLoadingRequest_GetHttpHeader(OH_AVMediaSourceLoadingRequest *request)
{
    CHECK_AND_RETURN_RET_LOG(request != nullptr, nullptr, "input request is nullptr!");
    MediaSourceLoadingRequestObject* requestObj = reinterpret_cast<MediaSourceLoadingRequestObject*>(request);
    CHECK_AND_RETURN_RET_LOG(requestObj->request_ != nullptr, nullptr, "request is null");
    std::map<std::string, std::string> headerMap = requestObj->request_->GetHeader();
    OH_AVHttpHeader* header = OH_AVHttpHeader_Create();
    CHECK_AND_RETURN_RET_LOG(header != nullptr, nullptr, "create OH_AVHttpHeader failed!");
    for (const auto& pair : headerMap) {
        OH_AVHttpHeader_AddRecord(header, pair.first.c_str(), pair.second.c_str());
    }
    return header;
}

int32_t OH_AVMediaSourceLoadingRequest_RespondData(
    OH_AVMediaSourceLoadingRequest *request, int64_t uuid, int64_t offset, const uint8_t *data, uint64_t dataSize)
{
    CHECK_AND_RETURN_RET_LOG(request != nullptr, AV_ERR_INVALID_VAL, "input request is nullptr!");
    CHECK_AND_RETURN_RET_LOG(data != nullptr, AV_ERR_INVALID_VAL, "input data is nullptr!");
    MediaSourceLoadingRequestObject* requestObj = reinterpret_cast<MediaSourceLoadingRequestObject*>(request);
    CHECK_AND_RETURN_RET_LOG(requestObj->request_ != nullptr, AV_ERR_INVALID_VAL, "request is null");
    auto buffer = std::make_shared<AVSharedMemoryBase>(static_cast<int32_t>(dataSize),
        AVSharedMemory::FLAGS_READ_WRITE, "userBuffer");
    CHECK_AND_RETURN_RET_LOG(buffer != nullptr, AV_ERR_INVALID_VAL, "get buffer fail");
    buffer->Init();
    buffer->Write(data, dataSize);
    return requestObj->request_->RespondData(uuid, offset, buffer);
}

void OH_AVMediaSourceLoadingRequest_RespondHeader(
    OH_AVMediaSourceLoadingRequest *request, int64_t uuid, OH_AVHttpHeader *header, const char *redirectUrl)
{
    CHECK_AND_RETURN_LOG(request != nullptr, "input request is nullptr!");
    MediaSourceLoadingRequestObject* requestObj = reinterpret_cast<MediaSourceLoadingRequestObject*>(request);
    CHECK_AND_RETURN_LOG(requestObj->request_ != nullptr, "request is null");
    std::map<std::string, std::string> headerMap;
    if (header != nullptr) {
        headerMap = header->records;
    }
    std::string redirectUrlStr = (redirectUrl != nullptr) ? std::string(redirectUrl) : "";
    requestObj->request_->RespondHeader(uuid, headerMap, redirectUrlStr);
}

void OH_AVMediaSourceLoadingRequest_FinishLoading(
    OH_AVMediaSourceLoadingRequest *request, int64_t uuid, AVLoadingRequestError error)
{
    CHECK_AND_RETURN_LOG(request != nullptr, "input request is nullptr!");
    MediaSourceLoadingRequestObject* requestObj = reinterpret_cast<MediaSourceLoadingRequestObject*>(request);
    CHECK_AND_RETURN_LOG(requestObj->request_ != nullptr, "request is null");
    requestObj->request_->FinishLoading(uuid, static_cast<int32_t>(error));
}
