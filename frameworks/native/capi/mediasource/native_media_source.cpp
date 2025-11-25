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
#include "media_source.h"
#include "avmedia_source.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_PLAYER, "NativeMediaSource" };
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
    CHECK_AND_RETURN_RET_LOG(std::string(key).length() > 0, AV_ERR_INVALID_VAL, "input key is empty!");
    CHECK_AND_RETURN_RET_LOG(std::string(context).length() > 0, AV_ERR_INVALID_VAL, "input context is empty!");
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
    *count = static_cast<int>(header->records.size());
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVHttpHeader_GetRecord(OH_AVHttpHeader *header, int index, char **key, char **value)
{
    CHECK_AND_RETURN_RET_LOG(header != nullptr, AV_ERR_INVALID_VAL, "input header is nullptr!");
    CHECK_AND_RETURN_RET_LOG(key != nullptr, AV_ERR_INVALID_VAL, "input key is nullptr!");
    CHECK_AND_RETURN_RET_LOG(value != nullptr, AV_ERR_INVALID_VAL, "input value is nullptr!");
    
    std::lock_guard<std::mutex> lock(header->recordsMutex);
    CHECK_AND_RETURN_RET_LOG(index >= 0 && static_cast<size_t>(index) < header->records.size(),
        AV_ERR_INVALID_VAL, "input index is invalid!");
    auto it = header->records.begin();
    std::advance(it, index);
    *key = strdup(it->first.c_str());
    CHECK_AND_RETURN_RET_LOG(*key != nullptr, AV_ERR_NO_MEMORY, "strdup failed for key!");
    *value = strdup(it->second.c_str());
    if (*value == nullptr) {
        MEDIA_LOGI("strdup failed for value!");
        free(*key);
        *key = nullptr;
        return AV_ERR_NO_MEMORY;
    }
    return AV_ERR_OK;
}

OH_AVErrCode OH_MediaSource_SetMimeType(OH_MediaSource *mediasource, char *mimetype)
{
    CHECK_AND_RETURN_RET_LOG(mediasource != nullptr, AV_ERR_INVALID_VAL, "input mediasource is nullptr!");
    CHECK_AND_RETURN_RET_LOG(mimetype != nullptr, AV_ERR_INVALID_VAL, "input mimetype is nullptr!");
    CHECK_AND_RETURN_RET_LOG(std::string(mimetype).length() > 0, AV_ERR_INVALID_VAL, "mimetype is empty!");
    MediaSourceObject* mediasourceObj = static_cast<MediaSourceObject*>(mediasource);
    CHECK_AND_RETURN_RET_LOG(mediasourceObj->mediasource_ != nullptr, AV_ERR_INVALID_VAL, "mediasource is null");
    mediasourceObj->mediasource_->SetMimeType(std::string(mimetype));
    return AV_ERR_OK;
}

OH_MediaSource *OH_MediaSource_CreateWithUrl(const char *url, OH_AVHttpHeader *header)
{
    CHECK_AND_RETURN_RET_LOG(url != nullptr, nullptr, "input url is nullptr!");
    CHECK_AND_RETURN_RET_LOG(header != nullptr, nullptr, "input header is nullptr!");

    std::map<std::string, std::string> recordsCopy;
    {
        std::lock_guard<std::mutex> lock(header->recordsMutex);
        recordsCopy = header->records;
    }
    std::shared_ptr<AVMediaSource> avMediaSource = std::make_shared<AVMediaSource>(url, recordsCopy);
    CHECK_AND_RETURN_RET_LOG(avMediaSource != nullptr, nullptr, "create AVMediaSource failed!");

    MediaSourceObject* mediasourceObj = new(std::nothrow) MediaSourceObject(avMediaSource);
    CHECK_AND_RETURN_RET_LOG(mediasourceObj != nullptr, nullptr, "create MediaSourceObject failed!");

    return static_cast<OH_MediaSource*>(mediasourceObj);
}
