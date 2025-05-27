/*
 * Copyright (C) 2021 Huawei Device Co., Ltd.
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
#include "media_server_manager.h"
#include "media_log.h"
#include "media_errors.h"
#include "avsharedmemory_ipc.h"
#include "media_data_source_proxy.h"
#include "media_dfx.h"
#include "surface_buffer.h"
#include "standard_avmetadata_helper_service.h"

namespace OHOS {
namespace Media {
sptr<StandardAvmetadataHelperService> StandardAvmetadataHelperService::Create()
{
    sptr<StandardAvmetadataHelperService> avMetadataHelper = new(std::nothrow) StandardAvmetadataHelperService();
    CHECK_AND_RETURN_RET_LOG(avMetadataHelper != nullptr, nullptr, "failed to new StandardAvmetadataHelperServiceStub");

    int32_t ret = avMetadataHelper->Init();
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, nullptr, "failed to avmetadatahlper stub init");
    return avMetadataHelper;
}

int32_t StandardAvmetadataHelperService::Init()
{
    std::unique_lock<std::mutex> lock(mutex_);
    avMetadateHelperServer_ = AVMetadataHelperServer::Create();
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY,
        "failed to create AVMetadataHelper Service");
    return MSERR_OK;
}

StandardAvmetadataHelperService::StandardAvmetadataHelperService()
{
    MEDIA_LOGD("0x%{public}06" PRIXPTR " Instances create", FAKE_POINTER(this));
}

StandardAvmetadataHelperService::~StandardAvmetadataHelperService()
{
    MEDIA_LOGD("0x%{public}06" PRIXPTR " Instances destroy", FAKE_POINTER(this));
}

int32_t StandardAvmetadataHelperService::DestroyStub()
{
    helperCallback_ = nullptr;
    avMetadateHelperServer_ = nullptr;
    MediaServerManager::GetInstance().DestroyStubObject(MediaServerManager::AVMETADATAHELPER, AsObject());
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::SetSource(const std::string &uri, int32_t usage)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    return avMetadateHelperServer_->SetSource(uri, usage);
}

int32_t StandardAvmetadataHelperService::SetSource(int32_t fd, int64_t offset, int64_t size, int32_t usage)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    return avMetadateHelperServer_->SetSource(fd, offset, size, usage);
}

int32_t StandardAvmetadataHelperService::SetSource(const sptr<IRemoteObject> &object)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(object != nullptr, MSERR_NO_MEMORY, "set mediadatasrc object is nullptr");
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");

    sptr<IStandardMediaDataSource> proxy = iface_cast<IStandardMediaDataSource>(object);
    CHECK_AND_RETURN_RET_LOG(proxy != nullptr, MSERR_NO_MEMORY, "failed to convert MediaDataSourceProxy");

    std::shared_ptr<IMediaDataSource> mediaDataSrc = std::make_shared<MediaDataCallback>(proxy);
    CHECK_AND_RETURN_RET_LOG(mediaDataSrc != nullptr, MSERR_NO_MEMORY, "failed to new MetaListenerCallback");

    return avMetadateHelperServer_->SetSource(mediaDataSrc);
}

int32_t StandardAvmetadataHelperService::ResolveMetadata(int32_t key, std::string& value)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    value = avMetadateHelperServer_->ResolveMetadata(key);
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::ResolveMetadataMap(std::unordered_map<int32_t, std::string>& map)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    map = avMetadateHelperServer_->ResolveMetadata();
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::GetAVMetadata(std::shared_ptr<Meta>& meta)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    meta = avMetadateHelperServer_->GetAVMetadata();
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::FetchArtPicture(std::shared_ptr<AVSharedMemory>& avShareMemory)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    avShareMemory = avMetadateHelperServer_->FetchArtPicture();
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::FetchFrameAtTime(int64_t timeUs,
    int32_t option, const OutputConfiguration &param, std::shared_ptr<AVSharedMemory>& avShareMemory)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    avShareMemory = avMetadateHelperServer_->FetchFrameAtTime(timeUs, option, param);
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::FetchFrameYuv(int64_t timeUs,
    int32_t option, const OutputConfiguration &param, std::shared_ptr<AVBuffer>& buffer)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    buffer =  avMetadateHelperServer_->FetchFrameYuv(timeUs, option, param);
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::Release()
{
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "avmetadatahelper server is nullptr");
    avMetadateHelperServer_->Release();
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::SetHelperCallback()
{
    MEDIA_LOGD("SetHelperCallback");
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, MSERR_NO_MEMORY, "metadata server is nullptr");
    return avMetadateHelperServer_->SetHelperCallback(helperCallback_);
}

int32_t StandardAvmetadataHelperService::SetListenerObject(const sptr<IRemoteObject> &object)
{
    CHECK_AND_RETURN_RET_LOG(object != nullptr, MSERR_NO_MEMORY, "set listener object is nullptr");

    sptr<IStandardHelperListener> listener = iface_cast<IStandardHelperListener>(object);
    CHECK_AND_RETURN_RET_LOG(listener != nullptr, MSERR_NO_MEMORY, "failed to convert IStandardHelperListener");

    std::shared_ptr<HelperCallback> callback = std::make_shared<HelperListenerCallback>(listener);
    CHECK_AND_RETURN_RET_LOG(callback != nullptr, MSERR_NO_MEMORY, "failed to new HelperListenerCallback");

    helperCallback_ = callback;
    return MSERR_OK;
}

int32_t StandardAvmetadataHelperService::GetTimeByFrameIndex(uint32_t index, uint64_t &time)
{
    MEDIA_LOGI("GetTimeByFrameIndex");
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, 0, "avmetadatahelper server is nullptr");
    return avMetadateHelperServer_->GetTimeByFrameIndex(index, time);
}

int32_t StandardAvmetadataHelperService::GetFrameIndexByTime(uint64_t time, uint32_t &index)
{
    std::unique_lock<std::mutex> lock(mutex_);
    CHECK_AND_RETURN_RET_LOG(avMetadateHelperServer_ != nullptr, 0, "avmetadatahelper server is nullptr");
    return avMetadateHelperServer_->GetFrameIndexByTime(time, index);
}
} // namespace Media
} // namespace OHOS
