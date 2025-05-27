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

#ifndef OHOS_MEDIA_ISTANDARDAVMETADATAHELPERSERVICE_H
#define OHOS_MEDIA_ISTANDARDAVMETADATAHELPERSERVICE_H

#include <cstdint>
#include <unordered_map>
#include <iremote_broker.h>
#include <string_ex.h>
#include "avbuffer.h"
#include "avmetadatahelper_service.h"
#include "avsharedmemory.h"
#include "meta.h"

using OHOS::Media::OutputConfiguration;
using OHOS::Media::AVSharedMemory;
using OHOS::Media::Meta;
using OHOS::Media::AVBuffer;

namespace OHOS {
namespace Media {

enum class IStandardAvmetadataHelperServiceIpcCode {
    COMMAND_SET_SOURCE = 0,
    COMMAND_SET_SOURCE_IN_INT_IN_LONG_IN_LONG_IN_INT = 1,
    COMMAND_SET_SOURCE_IN_IREMOTEOBJECT = 2,
    COMMAND_RESOLVE_METADATA = 3,
    COMMAND_RESOLVE_METADATA_MAP = 4,
    COMMAND_FETCH_ART_PICTURE = 5,
    COMMAND_FETCH_FRAME_AT_TIME = 6,
    COMMAND_FETCH_FRAME_YUV = 7,
    COMMAND_RELEASE = 8,
    COMMAND_DESTROY_STUB = 9,
    COMMAND_SET_HELPER_CALLBACK = 10,
    COMMAND_SET_LISTENER_OBJECT = 11,
    COMMAND_GET_A_V_METADATA = 12,
    COMMAND_GET_TIME_BY_FRAME_INDEX = 13,
    COMMAND_GET_FRAME_INDEX_BY_TIME = 14,
};

class IStandardAvmetadataHelperService : public IRemoteBroker {
public:
    DECLARE_INTERFACE_DESCRIPTOR(u"OHOS.Media.IStandardAvmetadataHelperService");

    virtual ErrCode SetSource(
        const std::string& uri,
        int32_t usage) = 0;

    virtual ErrCode SetSource(
        int32_t fd,
        int64_t offset,
        int64_t size,
        int32_t usage) = 0;

    virtual ErrCode SetSource(
        const sptr<IRemoteObject>& object) = 0;

    virtual ErrCode ResolveMetadata(
        int32_t key,
        std::string& value) = 0;

    virtual ErrCode ResolveMetadataMap(
        std::unordered_map<int32_t, std::string>& map) = 0;

    virtual ErrCode FetchArtPicture(
        std::shared_ptr<AVSharedMemory>& avShareMemory) = 0;

    virtual ErrCode FetchFrameAtTime(
        int64_t timeUs,
        int32_t options,
        const OutputConfiguration& param,
        std::shared_ptr<AVSharedMemory>& avShareMemory) = 0;

    virtual ErrCode FetchFrameYuv(
        int64_t timeUs,
        int32_t options,
        const OutputConfiguration& param,
        std::shared_ptr<AVBuffer>& buffer) = 0;

    virtual ErrCode Release() = 0;

    virtual ErrCode DestroyStub() = 0;

    virtual ErrCode SetHelperCallback() = 0;

    virtual ErrCode SetListenerObject(
        const sptr<IRemoteObject>& object) = 0;

    virtual ErrCode GetAVMetadata(
        std::shared_ptr<Meta>& meta) = 0;

    virtual ErrCode GetTimeByFrameIndex(
        uint32_t index,
        uint64_t& time) = 0;

    virtual ErrCode GetFrameIndexByTime(
        uint64_t time,
        uint32_t& index) = 0;
protected:
    const int VECTOR_MAX_SIZE = 102400;
    const int LIST_MAX_SIZE = 102400;
    const int SET_MAX_SIZE = 102400;
    const int MAP_MAX_SIZE = 102400;
};
} // namespace Media
} // namespace OHOS
#endif // OHOS_MEDIA_ISTANDARDAVMETADATAHELPERSERVICE_H

