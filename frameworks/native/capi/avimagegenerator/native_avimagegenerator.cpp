/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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
#include <mutex>
#include <securec.h>
#include "avimagegenerator.h"
#include "avimagegenerator_base.h"
#include "avmetadatahelper.h"
#include "media_errors.h"
#include "media_log.h"
#include "native_mfmagic.h"
#include "native_player_magic.h"
#include "native_window.h"
#include "pixelmap_native_impl.h"
#include "pixelmap_native.h"

using namespace OHOS::Media;
using namespace OHOS::DrmStandard;
class NativeAvimagegeneratorCallback;
namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_PLAYER, "NativeAVImageGenerator"};
}

struct AvimagegeneratorObject : public OH_AVImageGenerator {
    explicit AvimagegeneratorObject(const std::shared_ptr<AVMetadataHelper> &avimagegeneratorhelper)
        : avimagegeneratorhelper_(avimagegeneratorhelper) {}
    ~AvimagegeneratorObject() = default;

    const std::shared_ptr<AVMetadataHelper> avimagegeneratorhelper_ = nullptr;
    std::atomic<bool> isReleased_ = false;
};

OH_AVImageGenerator* OH_AVImageGenerator_Create(void)
{
    std::shared_ptr<AVMetadataHelper> avimagegenerator = AVMetadataHelperFactory::CreateAVMetadataHelper();
    CHECK_AND_RETURN_RET_LOG(avimagegenerator != nullptr, nullptr,
        "Failed to AVMetadataHelperFactory::CreateAVMetadataHelper");
    AvimagegeneratorObject *avimagegeneratorObj = new(std::nothrow) AvimagegeneratorObject(avimagegenerator);
    CHECK_AND_RETURN_RET_LOG(avimagegeneratorObj != nullptr, nullptr, "Failed to new avimagegeneratorObj");
    MEDIA_LOGI("0x%{public}06" PRIXPTR " OH_AVImageGenerator_Create", FAKE_POINTER(avimagegeneratorObj));
    return avimagegeneratorObj;
}

OH_AVErrCode OH_AVImageGenerator_SetFDSource(OH_AVImageGenerator* generator, int32_t fd, int64_t offset, int64_t size)
{
    CHECK_AND_RETURN_RET_LOG(generator != nullptr, AV_ERR_INVALID_VAL, "Input generator is nullptr!");
    struct AvimagegeneratorObject *avimagegeneratorObj = reinterpret_cast<AvimagegeneratorObject *>(generator);
    CHECK_AND_RETURN_RET_LOG(avimagegeneratorObj->avimagegeneratorhelper_ != nullptr,
         AV_ERR_INVALID_VAL, "Avimagegeneratorhelper_ is null");
    CHECK_AND_RETURN_RET_LOG(fd >= 0, AV_ERR_INVALID_VAL, "Fd is invalid");
    int32_t ret = avimagegeneratorObj->avimagegeneratorhelper_->SetSource(fd, offset, size);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_UNKNOWN, "Avimagegeneratorhelper_ setFdSource failed");
    return AV_ERR_OK;
}

/**
 * The default size of the image is the same as the original size of the given video resource
 * The default color value is NV12
 */
OH_AVErrCode OH_AVImageGenerator_FetchFrameByTime(OH_AVImageGenerator* generator, int64_t timeUs,
    OH_AVImageQueryOptions options, OH_PixelmapNative** pixelMap) {
    CHECK_AND_RETURN_RET_LOG(generator != nullptr, AV_ERR_INVALID_VAL, "Input generator is nullptr");
    struct AvimagegeneratorObject *avimagegeneratorObj = reinterpret_cast<AvimagegeneratorObject *>(generator);
    CHECK_AND_RETURN_RET_LOG(avimagegeneratorObj->avimagegeneratorhelper_ != nullptr,AV_ERR_INVALID_VAL,
         "Avimagegeneratorhelper_ is null");
    PixelMapParams param = {200, 200, PixelFormat::RGB_565};
    std::shared_ptr<PixelMap> input = avimagegeneratorObj->avimagegeneratorhelper_->
        FetchFrameYuv(timeUs, options, param);
    CHECK_AND_RETURN_RET_LOG(input != nullptr, AV_ERR_UNKNOWN, "FetchFrameByTime failed.");
    auto pixelmapNative = new OH_PixelmapNative(input);
    CHECK_AND_RETURN_RET_LOG(pixelmapNative != nullptr, AV_ERR_NO_MEMORY, "FetchFrameByTime failed.");
    *pixelMap = pixelmapNative;
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVImageGenerator_Release(OH_AVImageGenerator* generator)
{
    CHECK_AND_RETURN_RET_LOG(generator != nullptr, AV_ERR_INVALID_VAL, "Input generator is nullptr");
    struct AvimagegeneratorObject *avimagegeneratorObj = reinterpret_cast<AvimagegeneratorObject *>(generator);
    CHECK_AND_RETURN_RET_LOG(avimagegeneratorObj->avimagegeneratorhelper_ != nullptr, AV_ERR_INVALID_VAL,
        "Avimagegeneratorhelper_ is null");
    CHECK_AND_RETURN_RET_LOG(!avimagegeneratorObj->isReleased_.load(), AV_ERR_OK, "Generator alreay isReleased");
    avimagegeneratorObj->avimagegeneratorhelper_->Release();
    avimagegeneratorObj->isReleased_.store(true);
    return AV_ERR_OK;
}
