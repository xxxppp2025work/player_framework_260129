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

#ifndef OHOS_MEDIA_STANDARDAVMETADATAHELPERSERVICEPROXY_H
#define OHOS_MEDIA_STANDARDAVMETADATAHELPERSERVICEPROXY_H

#include <iremote_proxy.h>
#include "istandard_avmetadata_helper_service.h"

namespace OHOS {
namespace Media {

class StandardAvmetadataHelperServiceProxy : public IRemoteProxy<IStandardAvmetadataHelperService> {
public:
    explicit StandardAvmetadataHelperServiceProxy(
        const sptr<IRemoteObject>& remote)
        : IRemoteProxy<IStandardAvmetadataHelperService>(remote)
    {}

    virtual ~StandardAvmetadataHelperServiceProxy() override
    {}

    ErrCode SetSource(
        const std::string& uri,
        int32_t usage) override;

    ErrCode SetSource(
        int32_t fd,
        int64_t offset,
        int64_t size,
        int32_t usage) override;

    ErrCode SetSource(
        const sptr<IRemoteObject>& object) override;

    ErrCode ResolveMetadata(
        int32_t key,
        std::string& value) override;

    ErrCode ResolveMetadataMap(
        std::unordered_map<int32_t, std::string>& map) override;

    ErrCode FetchArtPicture(
        std::shared_ptr<AVSharedMemory>& avShareMemory) override;

    ErrCode FetchFrameAtTime(
        int64_t timeUs,
        int32_t options,
        const OutputConfiguration& param,
        std::shared_ptr<AVSharedMemory>& avShareMemory) override;

    ErrCode FetchFrameYuv(
        int64_t timeUs,
        int32_t options,
        const OutputConfiguration& param,
        std::shared_ptr<AVBuffer>& buffer) override;

    ErrCode Release() override;

    ErrCode DestroyStub() override;

    ErrCode SetHelperCallback() override;

    ErrCode SetListenerObject(
        const sptr<IRemoteObject>& object) override;

    ErrCode GetAVMetadata(
        std::shared_ptr<Meta>& meta) override;

    ErrCode GetTimeByFrameIndex(
        uint32_t index,
        uint64_t& time) override;

    ErrCode GetFrameIndexByTime(
        uint64_t time,
        uint32_t& index) override;

private:
    static inline BrokerDelegator<StandardAvmetadataHelperServiceProxy> delegator_;
};
} // namespace Media
} // namespace OHOS
#endif // OHOS_MEDIA_STANDARDAVMETADATAHELPERSERVICEPROXY_H

