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

#include "native_avmedia_source_common.h"

typedef struct OH_AVHttpHeader {
    std::map<std::string, std::string> records;
    std::mutex recordsMutex;
} OH_AVHttpHeader;

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_PLAYER, "NativeAVMediaSource" };
    constexpr size_t MAX_STRING_LENGTH = 4096;
}

using namespace OHOS;
using namespace OHOS::Media;

OH_AVHttpHeader *OH_AVHttpHeader_Create(void)
{
    OH_AVHttpHeader *header = new(std::nothrow) OH_AVHttpHeader();
    CHECK_AND_RETURN_RET_LOG(header != nullptr, nullptr, "create OH_AVHttpHeader failed!");
    return header;
}

OH_AVErrCode OH_AVHttpHeader_Destroy(OH_AVHttpHeader *header)
{
    CHECK_AND_RETURN_RET_LOG(header != nullptr, AV_ERR_INVALID_VAL, "input header is nullptr!");
    delete header;
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVHttpHeader_AddRecord(OH_AVHttpHeader *header, const char *key, const char *context)
{
    CHECK_AND_RETURN_RET_LOG(header != nullptr, AV_ERR_INVALID_VAL, "input header is nullptr!");
    CHECK_AND_RETURN_RET_LOG(key != nullptr, AV_ERR_INVALID_VAL, "input key is nullptr!");
    CHECK_AND_RETURN_RET_LOG(context != nullptr, AV_ERR_INVALID_VAL, "input context is nullptr!");
    
    size_t keyLen = strnlen(key, MAX_STRING_LENGTH + 1);
    if (keyLen == 0 || keyLen > MAX_STRING_LENGTH) {
        MEDIA_LOGI("input key is empty or exceeds maximum length!");
        return AV_ERR_INVALID_VAL;
    }
    
    size_t contextLen = strnlen(context, MAX_STRING_LENGTH + 1);
    if (contextLen == 0 || contextLen > MAX_STRING_LENGTH) {
        MEDIA_LOGI("input context is empty or exceeds maximum length!");
        return AV_ERR_INVALID_VAL;
    }
    
    std::lock_guard<std::mutex> lock(header->recordsMutex);
    auto result = header->records.emplace(key, context);
    if (!result.second) {
        return AV_ERR_INVALID_VAL;
    }
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVHttpHeader_GetCount(OH_AVHttpHeader *header, int *count)
{
    CHECK_AND_RETURN_RET_LOG(header != nullptr, AV_ERR_INVALID_VAL, "input header is nullptr!");
    CHECK_AND_RETURN_RET_LOG(count != nullptr, AV_ERR_INVALID_VAL, "input count is nullptr!");
    std::lock_guard<std::mutex> lock(header->recordsMutex);
    size_t recordSize = header->records.size();
    if (recordSize > static_cast<size_t>(INT_MAX)) {
        MEDIA_LOGI("header records size exceeds INT_MAX!");
        return AV_ERR_INVALID_VAL;
    }
    *count = static_cast<int>(recordSize);
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVHttpHeader_GetRecord(OH_AVHttpHeader *header, int index, char **key, char **value)
{
    CHECK_AND_RETURN_RET_LOG(header != nullptr, AV_ERR_INVALID_VAL, "input header is nullptr!");
    CHECK_AND_RETURN_RET_LOG(key != nullptr, AV_ERR_INVALID_VAL, "input key is nullptr!");
    CHECK_AND_RETURN_RET_LOG(value != nullptr, AV_ERR_INVALID_VAL, "input value is nullptr!");
    
    *key = nullptr;
    *value = nullptr;
    
    std::lock_guard<std::mutex> lock(header->recordsMutex);
    CHECK_AND_RETURN_RET_LOG(index >= 0 && static_cast<size_t>(index) < header->records.size(),
        AV_ERR_INVALID_VAL, "input index is invalid!");
    auto it = header->records.begin();
    std::advance(it, index);
    *key = strdup(it->first.c_str());
    if (*key == nullptr) {
        MEDIA_LOGI("strdup failed for key!");
        return AV_ERR_NO_MEMORY;
    }
    *value = strdup(it->second.c_str());
    if (*value == nullptr) {
        MEDIA_LOGI("strdup failed for value!");
        free(*key);
        *key = nullptr;
        return AV_ERR_NO_MEMORY;
    }
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMediaSource_SetMimeType(OH_AVMediaSource *mediasource, char *mimetype)
{
    CHECK_AND_RETURN_RET_LOG(mediasource != nullptr, AV_ERR_INVALID_VAL, "input mediasource is nullptr!");
    CHECK_AND_RETURN_RET_LOG(mimetype != nullptr, AV_ERR_INVALID_VAL, "input mimetype is nullptr!");
    
    size_t mimetypeLen = strnlen(mimetype, MAX_STRING_LENGTH + 1);
    if (mimetypeLen == 0 || mimetypeLen > MAX_STRING_LENGTH) {
        MEDIA_LOGI("mimetype is empty or exceeds maximum length!");
        return AV_ERR_INVALID_VAL;
    }
    
    MediaSourceObject* mediasourceObj = static_cast<MediaSourceObject*>(mediasource);
    CHECK_AND_RETURN_RET_LOG(mediasourceObj->mediasource_ != nullptr, AV_ERR_INVALID_VAL, "mediasource is null");
    mediasourceObj->mediasource_->SetMimeType(std::string(mimetype));
    return AV_ERR_OK;
}

OH_AVMediaSource *OH_AVMediaSource_CreateWithUrl(const char *url, OH_AVHttpHeader *header)
{
    CHECK_AND_RETURN_RET_LOG(url != nullptr, nullptr, "input url is nullptr!");
    CHECK_AND_RETURN_RET_LOG(header != nullptr, nullptr, "input header is nullptr!");
    
    size_t urlLen = strnlen(url, MAX_STRING_LENGTH + 1);
    if (urlLen == 0 || urlLen > MAX_STRING_LENGTH) {
        MEDIA_LOGI("url is empty or exceeds maximum length!");
        return nullptr;
    }
    
    std::shared_ptr<AVMediaSource> avMediaSource = nullptr;
    try {
        std::map<std::string, std::string> recordsCopy;
        {
            std::lock_guard<std::mutex> lock(header->recordsMutex);
            recordsCopy = header->records;
        }
        
        avMediaSource = std::make_shared<AVMediaSource>(url, recordsCopy);
    } catch (const std::bad_alloc &e) {
        MEDIA_LOGI("Failed to allocate AVMediaSource: %{public}s", e.what());
        return nullptr;
    } catch (const std::exception &e) {
        MEDIA_LOGI("Exception when creating AVMediaSource: %{public}s", e.what());
        return nullptr;
    }
    
    if (avMediaSource == nullptr) {
        MEDIA_LOGI("Failed to create AVMediaSource!");
        return nullptr;
    }
    
    MediaSourceObject* mediasourceObj = new(std::nothrow) MediaSourceObject(avMediaSource);
    if (mediasourceObj == nullptr) {
        MEDIA_LOGI("Failed to allocate MediaSourceObject!");
        return nullptr;
    }
    
    return static_cast<OH_AVMediaSource*>(mediasourceObj);
}

const char *OH_AVMediaSourceLoadingRequest_GetUrl(OH_AVMediaSourceLoadingRequest *request)
{
    CHECK_AND_RETURN_RET_LOG(request != nullptr, nullptr, "input request is nullptr!");
    MediaSourceLoadingRequestObject* requestObj = reinterpret_cast<MediaSourceLoadingRequestObject*>(request);
    CHECK_AND_RETURN_RET_LOG(requestObj->request_ != nullptr, nullptr, "request is null");
    std::string url = requestObj->request_->GetUrl();
    char* urlCopy = static_cast<char*>(malloc(url.size() + 1));
    CHECK_AND_RETURN_RET_LOG(urlCopy != nullptr, nullptr, "malloc failed");
    memcpy(urlCopy, url.c_str(), url.size() + 1);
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

// OH_AVMediaSource *OH_AVMediaSource_CreateWithStreamData(const std::vector<AVPlayMediaStreamTmp>& streamList)
// {
//     CHECK_AND_RETURN_RET_LOG(!streamList.empty(), nullptr, "input streamList is empty!");
//     auto avMediaSourceTmp = std::make_shared<AVMediaSourceTmp>();
//     for (const auto& stream : streamList) {
//         avMediaSourceTmp->AddAVPlayMediaStreamTmp(stream);
//     }
//     MediaSourceObject* mediasourceObj = new MediaSourceObject(avMediaSourceTmp);
//     return reinterpret_cast<OH_AVMediaSource*>(mediasourceObj);
// }