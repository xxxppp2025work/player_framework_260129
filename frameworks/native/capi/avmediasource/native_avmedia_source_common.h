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

#ifndef NATIVE_AVMEDIA_SOURCE_COMMON_H
#define NATIVE_AVMEDIA_SOURCE_COMMON_H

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

namespace OHOS {
namespace Media {

struct AVPlayMediaStreamTmp {
    std::string url;
    uint32_t width;
    uint32_t height;
    uint32_t bitrate;
};

// struct MediaSourceObject : public OH_AVMediaSource {
//     explicit MediaSourceObject(const std::shared_ptr<AVMediaSource> &aVMediaSource)
//         : mediasource_(aVMediaSource) {}

//     ~MediaSourceObject() = default;

//     const std::shared_ptr<AVMediaSource> mediasource_ = nullptr;
// };

struct MediaSourceLoadingRequestObject : public OH_AVMediaSourceLoadingRequest {
    explicit MediaSourceLoadingRequestObject(const std::shared_ptr<LoadingRequest>& req)
        : request_(req) {}
    
    ~MediaSourceLoadingRequestObject() = default;
    std::shared_ptr<LoadingRequest> request_;
};
}  // namespace Media
}  // namespace OHOS
#endif  // NATIVE_AVMEDIA_SOURCE_COMMON_H