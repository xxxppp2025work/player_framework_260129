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

#ifndef AVMETADATAHELPER_SERVICE_STUB_H
#define AVMETADATAHELPER_SERVICE_STUB_H

#include <map>
#include "istandard_avmetadata_helper_service.h"
#include "media_death_recipient.h"
#include "avmetadatahelper_server.h"
#include "i_standard_helper_listener.h"
#include "helper_listener_proxy.h"

namespace OHOS {
namespace Media {
class StandardAvmetadataHelperService : public StandardAvmetadataHelperServiceStub {
public:
    static sptr<StandardAvmetadataHelperService> Create();
    StandardAvmetadataHelperService();
    virtual ~StandardAvmetadataHelperService();
    int32_t Init();

    int32_t SetSource(const std::string &uri, int32_t usage) override;
    int32_t SetSource(int32_t fd, int64_t offset, int64_t size, int32_t usage) override;
    int32_t SetSource(const sptr<IRemoteObject> &object) override;
    int32_t ResolveMetadata(int32_t key, std::string& value) override;
    int32_t ResolveMetadataMap(std::unordered_map<int32_t, std::string>& map) override;
    int32_t GetAVMetadata(std::shared_ptr<Meta>& meta) override;
    int32_t FetchArtPicture(std::shared_ptr<AVSharedMemory>& avShareMemory) override;
    int32_t FetchFrameAtTime(int64_t timeUs,
        int32_t option, const OutputConfiguration &param, std::shared_ptr<AVSharedMemory>& avShareMemory) override;
    int32_t FetchFrameYuv(int64_t timeUs,
        int32_t option, const OutputConfiguration &param, std::shared_ptr<AVBuffer>& buffer) override;
    int32_t Release() override;
    int32_t DestroyStub() override;
    int32_t SetHelperCallback() override;
    int32_t SetListenerObject(const sptr<IRemoteObject> &object) override;
    int32_t GetTimeByFrameIndex(uint32_t index, uint64_t &time) override;
    int32_t GetFrameIndexByTime(uint64_t time, uint32_t &index) override;

private:
    std::shared_ptr<IAVMetadataHelperService> avMetadateHelperServer_ = nullptr;
    std::mutex mutex_;
    std::shared_ptr<HelperCallback> helperCallback_ = nullptr;
};
} // namespace Media
} // namespace OHOS
#endif // AVMETADATAHELPER_SERVICE_STUB_H
