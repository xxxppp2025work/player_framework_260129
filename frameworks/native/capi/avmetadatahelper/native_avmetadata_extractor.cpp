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

#include "media_log.h"
#include "media_errors.h"
#include "native_mfmagic.h"
#include "image_source.h"
#include "native_player_magic.h"
#include "avmetadata_extractor.h"
#include "avmetadatahelper.h"
#include "pixelmap_native_impl.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_METADATA, "NativeAVMetadataExtractor"};
    const std::string AV_KEY_STR_CUSTOMINFO = "customInfo";
}

using namespace OHOS::Media;

struct AVMetadataExtractorObject : public OH_AVMetadataExtractor {
    explicit AVMetadataExtractorObject(const std::shared_ptr<AVMetadataHelper> &aVMetadataHelper)
        : aVMetadataHelper_(aVMetadataHelper) {}
    ~AVMetadataExtractorObject() = default;

    const std::shared_ptr<AVMetadataHelper> aVMetadataHelper_ = nullptr;
    std::atomic<HelperState> state_ = HelperState::HELPER_STATE_IDLE;
};

static std::unique_ptr<PixelMap> ConvertMemToPixelMap(std::shared_ptr<AVSharedMemory> sharedMemory)
{
    CHECK_AND_RETURN_RET_LOG(sharedMemory != nullptr, nullptr, "SharedMem is nullptr");
    MEDIA_LOGI("FetchArtPicture size: %{public}d", sharedMemory->GetSize());
    SourceOptions sourceOptions;
    uint32_t errorCode = 0;
    std::unique_ptr<ImageSource> imageSource =
        ImageSource::CreateImageSource(sharedMemory->GetBase(), sharedMemory->GetSize(), sourceOptions, errorCode);
    CHECK_AND_RETURN_RET_LOG(imageSource != nullptr, nullptr, "Failed to create imageSource.");
    DecodeOptions decodeOptions;
    std::unique_ptr<PixelMap> pixelMap = imageSource->CreatePixelMap(decodeOptions, errorCode);
    CHECK_AND_RETURN_RET_LOG(pixelMap != nullptr, nullptr, "Failed to decode imageSource");
    return pixelMap;
}

OH_AVMetadataExtractor* OH_AVMetadataExtractor_Create(void)
{
    std::shared_ptr<AVMetadataHelper> aVMetadataHelper =  AVMetadataHelperFactory::CreateAVMetadataHelper();
    CHECK_AND_RETURN_RET_LOG(aVMetadataHelper != nullptr, nullptr,
                             "failed to AVMetadataHelperFactory::CreateAVMetadataHelper");

    struct AVMetadataExtractorObject *object = new(std::nothrow) AVMetadataExtractorObject(aVMetadataHelper);
    CHECK_AND_RETURN_RET_LOG(object != nullptr, nullptr, "failed to new AVMetadataExtractorObject");
    MEDIA_LOGI("0x%{public}06" PRIXPTR " OH_AVMetadataExtractor", FAKE_POINTER(object));

    return object;
}

OH_AVErrCode OH_AVMetadataExtractor_SetFDSource(OH_AVMetadataExtractor* extractor,
    int32_t fd, int64_t offset, int64_t size)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "input extractor is nullptr");
    struct AVMetadataExtractorObject *extractorObj = reinterpret_cast<AVMetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(extractorObj->aVMetadataHelper_ != nullptr, AV_ERR_INVALID_VAL,
                             "aVMetadataHelper_ is nullptr");

    CHECK_AND_RETURN_RET_LOG(fd >= 0, AV_ERR_INVALID_VAL, "fd is invalid");

    CHECK_AND_RETURN_RET_LOG(extractorObj->state_ == HelperState::HELPER_STATE_IDLE,
                             AV_ERR_INVALID_STATE, "Has set source once, unsupport set again");

    int32_t ret = extractorObj->aVMetadataHelper_->SetSource(fd, offset, size);
    extractorObj->state_ = ret == MSERR_OK ? HelperState::HELPER_STATE_RUNNABLE : HelperState::HELPER_ERROR;
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_INVALID_VAL, "aVMetadataHelper_ setFdSource failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMetadataExtractor_FetchMetadata(OH_AVMetadataExtractor* extractor, OH_AVFormat* avMetadata)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "input extractor is nullptr");
    struct AVMetadataExtractorObject *extractorObj = reinterpret_cast<AVMetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(extractorObj->aVMetadataHelper_ != nullptr, AV_ERR_INVALID_VAL,
                             "aVMetadataHelper_ is nullptr");
    
    CHECK_AND_RETURN_RET_LOG(extractorObj->state_ == HelperState::HELPER_STATE_RUNNABLE,
                             AV_ERR_INVALID_STATE, "Current state is not runnable, can't fetchMetadata.");

    std::shared_ptr<Meta> metaDataPtr = extractorObj->aVMetadataHelper_->GetAVMetadata();
    CHECK_AND_RETURN_RET_LOG(metaDataPtr != nullptr, AV_ERR_UNKNOWN, "Metadata get failed");

    metaDataPtr->Remove(AV_KEY_STR_CUSTOMINFO);

    auto ret = avMetadata->format_.SetMeta(metaDataPtr);
    CHECK_AND_RETURN_RET_LOG(ret, AV_ERR_UNKNOWN, "AvMetadata set failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMetadataExtractor_FetchAlbumCover(OH_AVMetadataExtractor* extractor, OH_PixelmapNative** pixelMap)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "input extractor is nullptr");
    struct AVMetadataExtractorObject *extractorObj = reinterpret_cast<AVMetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(extractorObj->aVMetadataHelper_ != nullptr, AV_ERR_INVALID_VAL,
                             "aVMetadataHelper_ is nullptr");

    CHECK_AND_RETURN_RET_LOG(extractorObj->state_ == HelperState::HELPER_STATE_RUNNABLE,
                             AV_ERR_INVALID_STATE, "Current state is not runnable, can't fetchAlbumCover.");

    std::shared_ptr<AVSharedMemory> sharedMemPtr = extractorObj->aVMetadataHelper_->FetchArtPicture();
    CHECK_AND_RETURN_RET_LOG(sharedMemPtr != nullptr, AV_ERR_UNKNOWN, "Album cover fetch failed");

    std::shared_ptr<PixelMap> pixelMapInner = ConvertMemToPixelMap(sharedMemPtr);
    CHECK_AND_RETURN_RET_LOG(pixelMapInner != nullptr, AV_ERR_UNKNOWN, "ConvertMemToPixelMap failed");

    *pixelMap = new OH_PixelmapNative(pixelMapInner);
    CHECK_AND_RETURN_RET_LOG(*pixelMap != nullptr, AV_ERR_NO_MEMORY, "create OH_PixelmapNative failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMetadataExtractor_Release(OH_AVMetadataExtractor* extractor)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "input extractor is nullptr");
    struct AVMetadataExtractorObject *extractorObj = reinterpret_cast<AVMetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(extractorObj->aVMetadataHelper_ != nullptr, AV_ERR_INVALID_VAL,
                             "aVMetadataHelper_ is nullptr");
    extractorObj->aVMetadataHelper_->Release();
    delete extractorObj;
    extractorObj = nullptr;
    extractor = nullptr;
    return AV_ERR_OK;
}