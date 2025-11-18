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

#include "media_source.h"
#include "native_avmedia_source_common.h"

#include <mutex>
#include <shared_mutex>

#include "media_log.h"
#include "string_ex.h"
#include "av_common.h"
#include "meta/meta.h"
#include "media_errors.h"
#include "surface_utils.h"
#include "native_window.h"
#include "native_mfmagic.h"
#include "native_averrors.h"
#include "native_player_magic.h"
#include "avmedia_source.h"

#include <vector>
#include <string>
#include <map>

typedef struct OH_AVHttpHeader {
    std::map<std::string, std::string> records;
} OH_AVHttpHeader;

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_PLAYER, "NativeAVMediaSource" };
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
    CHECK_AND_RETURN_RET_LOG(key != nullptr && strlen(key) > 0, AV_ERR_INVALID_VAL, "input key is nullptr or empty!");
    CHECK_AND_RETURN_RET_LOG(context != nullptr && strlen(context) > 0, AV_ERR_INVALID_VAL, "input context is nullptr or empty!");
    header->records.insert(std::make_pair(std::string(key), std::string(context)));
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVHttpHeader_GetCount(OH_AVHttpHeader *header, int *count)
{
    CHECK_AND_RETURN_RET_LOG(header != nullptr, AV_ERR_INVALID_VAL, "input header is nullptr!");
    CHECK_AND_RETURN_RET_LOG(count != nullptr, AV_ERR_INVALID_VAL, "input count is nullptr!");
    *count = static_cast<int>(header->records.size());
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVHttpHeader_GetRecord(OH_AVHttpHeader *header, int index, char **key, char **value)
{
    CHECK_AND_RETURN_RET_LOG(header != nullptr, AV_ERR_INVALID_VAL, "input header is nullptr!");
    CHECK_AND_RETURN_RET_LOG(key != nullptr, AV_ERR_INVALID_VAL, "input key is nullptr!");
    CHECK_AND_RETURN_RET_LOG(value != nullptr, AV_ERR_INVALID_VAL, "input valuevalue is nullptr!");
    CHECK_AND_RETURN_RET_LOG(index >= 0 && static_cast<size_t>(index) < header->records.size(),
        AV_ERR_INVALID_VAL, "input index is invalid!");
    auto it = header->records.begin();
    std::advance(it, index);
    *key = strdup(it->first.c_str());
    *value = strdup(it->second.c_str());
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMediaSource_SetMimeType(OH_AVMediaSource *mediasource, char *mimetype)
{
    CHECK_AND_RETURN_RET_LOG(mediasource != nullptr, AV_ERR_INVALID_VAL, "input mediasource is nullptr!");
    CHECK_AND_RETURN_RET_LOG(mimetype != nullptr && strlen(mimetype) > 0, AV_ERR_INVALID_VAL, "mimetype is empty!");
    MediaSourceObject* mediasourceObj = reinterpret_cast<MediaSourceObject*>(mediasource);
    CHECK_AND_RETURN_RET_LOG(mediasourceObj->mediasource_ != nullptr, AV_ERR_INVALID_VAL, "mediasource is null");
    mediasourceObj->mediasource_->SetMimeType(std::string(mimetype));
    return AV_ERR_OK;
}

OH_AVMediaSource *OH_AVMediaSource_CreateWithUrl(const char *url, OH_AVHttpHeader *header)
{
    CHECK_AND_RETURN_RET_LOG(url != nullptr && strlen(url) > 0, nullptr, "input url is nullptr or empty!");
    CHECK_AND_RETURN_RET_LOG(header != nullptr, nullptr, "input header is nullptr!");
    auto avMediaSourceTmp = std::make_shared<AVMediaSourceTmp>(url, header->records);
    MediaSourceObject* mediasourceObj = new MediaSourceObject(avMediaSourceTmp);
    return reinterpret_cast<OH_AVMediaSource*>(mediasourceObj);
}