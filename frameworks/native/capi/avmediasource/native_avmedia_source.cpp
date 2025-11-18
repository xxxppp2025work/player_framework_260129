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

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_PLAYER, "NativeAVMediaSource" };
}

using namespace OHOS;
using namespace OHOS::Media;

typedef struct OH_AVHttpHeader {
    std::vector<std::pair<std::string, std::string>> records;
} OH_AVHttpHeader;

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
    header->records.emplace_back(std::make_pair(std::string(key), std::string(context)));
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
    const auto& record = header->records.at(static_cast<size_t>(index));
    *key = strdup(record.first.c_str());
    *value = strdup(record.second.c_str());
    return AV_ERR_OK;
}