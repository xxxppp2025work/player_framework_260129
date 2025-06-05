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

#include "standard_avmetadata_helper_service_stub.h"

namespace OHOS {
namespace Media {

int32_t StandardAvmetadataHelperServiceStub::OnRemoteRequest(
    uint32_t code,
    MessageParcel& data,
    MessageParcel& reply,
    MessageOption& option)
{
    std::u16string localDescriptor = GetDescriptor();
    std::u16string remoteDescriptor = data.ReadInterfaceToken();
    if (localDescriptor != remoteDescriptor) {
        return ERR_TRANSACTION_FAILED;
    }
    switch (static_cast<IStandardAvmetadataHelperServiceIpcCode>(code)) {
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_SOURCE: {
            std::string uri = Str16ToStr8(data.ReadString16());
            int32_t usage = data.ReadInt32();
            ErrCode errCode = SetSource(uri, usage);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_SOURCE_IN_INT_IN_LONG_IN_LONG_IN_INT: {
            int32_t fd = data.ReadInt32();
            int64_t offset = data.ReadInt64();
            int64_t size = data.ReadInt64();
            int32_t usage = data.ReadInt32();
            ErrCode errCode = SetSource(fd, offset, size, usage);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_SOURCE_IN_IREMOTEOBJECT: {
            sptr<IRemoteObject> object = data.ReadRemoteObject();
            if (!object) {
                return ERR_INVALID_DATA;
            }

            ErrCode errCode = SetSource(object);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_RESOLVE_METADATA: {
            int32_t key = data.ReadInt32();
            std::string value;
            ErrCode errCode = ResolveMetadata(key, value);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            if (SUCCEEDED(errCode)) {
                if (!reply.WriteString16(Str8ToStr16(value))) {
                    return ERR_INVALID_DATA;
                }
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_RESOLVE_METADATA_MAP: {
            std::unordered_map<int32_t, std::string> map;
            ErrCode errCode = ResolveMetadataMap(map);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            if (SUCCEEDED(errCode)) {
                if (map.size() > static_cast<size_t>(MAP_MAX_SIZE)) {
                    return ERR_INVALID_DATA;
                }

                reply.WriteInt32(map.size());
                for (auto it1 = map.begin(); it1 != map.end(); ++it1) {
                    if (!reply.WriteInt32((it1->first))) {
                        return ERR_INVALID_DATA;
                    }
                    if (!reply.WriteString16(Str8ToStr16((it1->second)))) {
                        return ERR_INVALID_DATA;
                    }
                }
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_FETCH_ART_PICTURE: {
            std::shared_ptr<AVSharedMemory> avShareMemory;
            ErrCode errCode = FetchArtPicture(avShareMemory);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            if (SUCCEEDED(errCode)) {
                if (!reply.WriteParcelable(avShareMemory.get())) {
                    return ERR_INVALID_DATA;
                }
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_FETCH_FRAME_AT_TIME: {
            int64_t timeUs = data.ReadInt64();
            int32_t options = data.ReadInt32();
            std::unique_ptr<OutputConfiguration> param(data.ReadParcelable<OutputConfiguration>());
            if (!param) {
                return ERR_INVALID_DATA;
            }

            std::shared_ptr<AVSharedMemory> avShareMemory;
            ErrCode errCode = FetchFrameAtTime(timeUs, options, *param, avShareMemory);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            if (SUCCEEDED(errCode)) {
                if (!reply.WriteParcelable(avShareMemory.get())) {
                    return ERR_INVALID_DATA;
                }
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_FETCH_FRAME_YUV: {
            int64_t timeUs = data.ReadInt64();
            int32_t options = data.ReadInt32();
            std::unique_ptr<OutputConfiguration> param(data.ReadParcelable<OutputConfiguration>());
            if (!param) {
                return ERR_INVALID_DATA;
            }

            std::shared_ptr<AVBuffer> buffer;
            ErrCode errCode = FetchFrameYuv(timeUs, options, *param, buffer);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            if (SUCCEEDED(errCode)) {
                if (!reply.WriteParcelable(buffer.get())) {
                    return ERR_INVALID_DATA;
                }
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_RELEASE: {
            ErrCode errCode = Release();
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_DESTROY_STUB: {
            ErrCode errCode = DestroyStub();
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_HELPER_CALLBACK: {
            ErrCode errCode = SetHelperCallback();
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_LISTENER_OBJECT: {
            sptr<IRemoteObject> object = data.ReadRemoteObject();
            if (!object) {
                return ERR_INVALID_DATA;
            }

            ErrCode errCode = SetListenerObject(object);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_GET_A_V_METADATA: {
            std::shared_ptr<Meta> meta;
            ErrCode errCode = GetAVMetadata(meta);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            if (SUCCEEDED(errCode)) {
                if (!reply.WriteParcelable(meta.get())) {
                    return ERR_INVALID_DATA;
                }
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_GET_TIME_BY_FRAME_INDEX: {
            uint32_t index = data.ReadUint32();
            uint64_t time;
            ErrCode errCode = GetTimeByFrameIndex(index, time);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            if (SUCCEEDED(errCode)) {
                if (!reply.WriteUint64(time)) {
                    return ERR_INVALID_DATA;
                }
            }
            return ERR_NONE;
        }
        case IStandardAvmetadataHelperServiceIpcCode::COMMAND_GET_FRAME_INDEX_BY_TIME: {
            uint64_t time = data.ReadUint64();
            uint32_t index;
            ErrCode errCode = GetFrameIndexByTime(time, index);
            if (!reply.WriteInt32(errCode)) {
                return ERR_INVALID_VALUE;
            }
            if (SUCCEEDED(errCode)) {
                if (!reply.WriteUint32(index)) {
                    return ERR_INVALID_DATA;
                }
            }
            return ERR_NONE;
        }
        default:
            return IPCObjectStub::OnRemoteRequest(code, data, reply, option);
    }

    return ERR_TRANSACTION_FAILED;
}
} // namespace Media
} // namespace OHOS
