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

#include "standard_avmetadata_helper_service_proxy.h"

namespace OHOS {
namespace Media {

ErrCode StandardAvmetadataHelperServiceProxy::SetSource(
    const std::string& uri,
    int32_t usage)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteString16(Str8ToStr16(uri))) {
        return ERR_INVALID_DATA;
    }
    if (!data.WriteInt32(usage)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_SOURCE), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::SetSource(
    int32_t fd,
    int64_t offset,
    int64_t size,
    int32_t usage)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteInt32(fd)) {
        return ERR_INVALID_DATA;
    }
    if (!data.WriteInt64(offset)) {
        return ERR_INVALID_DATA;
    }
    if (!data.WriteInt64(size)) {
        return ERR_INVALID_DATA;
    }
    if (!data.WriteInt32(usage)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_SOURCE_IN_INT_IN_LONG_IN_LONG_IN_INT), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::SetSource(
    const sptr<IRemoteObject>& object)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteRemoteObject(object)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_SOURCE_IN_IREMOTEOBJECT), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::ResolveMetadata(
    int32_t key,
    std::string& value)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteInt32(key)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_RESOLVE_METADATA), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    value = Str16ToStr8(reply.ReadString16());
    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::ResolveMetadataMap(
    std::unordered_map<int32_t, std::string>& map)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }


    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_RESOLVE_METADATA_MAP), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    int32_t mapSize = reply.ReadInt32();
    for (int32_t i1 = 0; i1 < mapSize; ++i1) {
        int32_t key1 = reply.ReadInt32();
        std::string value1 = Str16ToStr8(reply.ReadString16());
        map[key1] = value1;
    }
    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::FetchArtPicture(
    std::shared_ptr<AVSharedMemory>& avShareMemory)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }


    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_FETCH_ART_PICTURE), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    avShareMemory = std::shared_ptr<AVSharedMemory>(reply.ReadParcelable<AVSharedMemory>());
    if (!avShareMemory) {
        return ERR_INVALID_DATA;
    }
    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::FetchFrameAtTime(
    int64_t timeUs,
    int32_t options,
    const OutputConfiguration& param,
    std::shared_ptr<AVSharedMemory>& avShareMemory)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteInt64(timeUs)) {
        return ERR_INVALID_DATA;
    }
    if (!data.WriteInt32(options)) {
        return ERR_INVALID_DATA;
    }
    if (!data.WriteParcelable(&param)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_FETCH_FRAME_AT_TIME), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    avShareMemory = std::shared_ptr<AVSharedMemory>(reply.ReadParcelable<AVSharedMemory>());
    if (!avShareMemory) {
        return ERR_INVALID_DATA;
    }
    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::FetchFrameYuv(
    int64_t timeUs,
    int32_t options,
    const OutputConfiguration& param,
    std::shared_ptr<AVBuffer>& buffer)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteInt64(timeUs)) {
        return ERR_INVALID_DATA;
    }
    if (!data.WriteInt32(options)) {
        return ERR_INVALID_DATA;
    }
    if (!data.WriteParcelable(&param)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_FETCH_FRAME_YUV), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    buffer = std::shared_ptr<AVBuffer>(reply.ReadParcelable<AVBuffer>());
    if (!buffer) {
        return ERR_INVALID_DATA;
    }
    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::Release()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_RELEASE), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::DestroyStub()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_DESTROY_STUB), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::SetHelperCallback()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_HELPER_CALLBACK), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::SetListenerObject(
    const sptr<IRemoteObject>& object)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteRemoteObject(object)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_SET_LISTENER_OBJECT), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::GetAVMetadata(
    std::shared_ptr<Meta>& meta)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }


    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_GET_A_V_METADATA), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    meta = std::shared_ptr<Meta>(reply.ReadParcelable<Meta>());
    if (!meta) {
        return ERR_INVALID_DATA;
    }
    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::GetTimeByFrameIndex(
    uint32_t index,
    uint64_t& time)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteUint32(index)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_GET_TIME_BY_FRAME_INDEX), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    time = reply.ReadUint64();
    return ERR_OK;
}

ErrCode StandardAvmetadataHelperServiceProxy::GetFrameIndexByTime(
    uint64_t time,
    uint32_t& index)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return ERR_INVALID_VALUE;
    }

    if (!data.WriteUint64(time)) {
        return ERR_INVALID_DATA;
    }

    sptr<IRemoteObject> remote = Remote();
    if (!remote) {
        return ERR_INVALID_DATA;
    }
    int32_t result = remote->SendRequest(
        static_cast<uint32_t>(IStandardAvmetadataHelperServiceIpcCode::COMMAND_GET_FRAME_INDEX_BY_TIME), data, reply, option);
    if (FAILED(result)) {
        return result;
    }

    ErrCode errCode = reply.ReadInt32();
    if (FAILED(errCode)) {
        return errCode;
    }

    index = reply.ReadUint32();
    return ERR_OK;
}
} // namespace Media
} // namespace OHOS
