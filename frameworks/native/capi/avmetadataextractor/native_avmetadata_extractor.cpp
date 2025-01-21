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
#include "avmetadataextractor.h"
#include "avmetadataextractor_base.h"
#include "avmetadatahelper.h"
#include "image_source.h"
#include "media_errors.h"
#include "media_log.h"
#include "native_mfmagic.h"
#include "native_player_magic.h"
#include "native_window.h"
#include "pixelmap_native_impl.h"

using namespace OHOS::Media;
using namespace OHOS::DrmStandard;
namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_METADATA, "NativeAVMetadata"};
}

const char* _CH_METADATA_ALBUM = g_Metadata[0].c_str();
const char* _CH_METADATA_ALBUM_ARTIST = g_Metadata[1].c_str();
const char* _CH_METADATA_ARTIST = g_Metadata[2].c_str();
const char* _CH_METADATA_AUTHOR = g_Metadata[3].c_str();
const char* _CH_METADATA_DATE_TIME = g_Metadata[4].c_str();
const char* _CH_METADATA_DATE_TIME_FORMAT =g_Metadata[5].c_str();
const char* _CH_METADATA_COMPOSER = g_Metadata[6].c_str();
const char* _CH_METADATA_DURATION = g_Metadata[7].c_str();
const char* _CH_METADATA_GENRE = g_Metadata[8].c_str();
const char* _CH_METADATA_HAS_AUDIO = g_Metadata[9].c_str();
const char* _CH_METADATA_HAS_VIDEO = g_Metadata[10].c_str();
const char* _CH_METADATA_MIME_TYPE = g_Metadata[11].c_str();
const char* _CH_METADATA_TRACK_COUNTS = g_Metadata[12].c_str();
const char* _CH_METADATA_SAMPLE_RATE = g_Metadata[13].c_str();
const char* _CH_METADATA_TITLE = g_Metadata[14].c_str();
const char* _CH_METADATA_VIDEO_HEIGHT = g_Metadata[15].c_str();
const char* _CH_METADATA_VIDEO_WIDTH = g_Metadata[16].c_str();
const char* _CH_METADATA_VIDEO_ORIENTATION = g_Metadata[17].c_str();
const char* _CH_METADATA_VIDEO_IS_HDR_VIVID = g_Metadata[18].c_str();
const char* _CH_METADATA_LOCATION_LATITUDE = g_Metadata[19].c_str();
const char* _CH_METADATA_LOCATION_LONGITUDE = g_Metadata[20].c_str();

struct MetadataExtractorObject : public OH_AVMetadataExtractor {
    explicit MetadataExtractorObject(const std::shared_ptr<AVMetadataHelper> &avmetadatahelper)
        : avmetadatahelper_(avmetadatahelper) {}
    ~MetadataExtractorObject() = default;

    const std::shared_ptr<AVMetadataHelper> avmetadatahelper_ = nullptr;
    std::atomic<bool> isReleased_ = false;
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
    std::shared_ptr<AVMetadataHelper> metadataextractor = AVMetadataHelperFactory::CreateAVMetadataHelper();
    CHECK_AND_RETURN_RET_LOG(metadataextractor != nullptr, nullptr,
        "Failed to AVMetadataHelperFactory::CreateAVMetadataHelper");

    MetadataExtractorObject* metadataextractorObj = new(std::nothrow) MetadataExtractorObject(metadataextractor);
    CHECK_AND_RETURN_RET_LOG(metadataextractorObj != nullptr, nullptr, "Failed to new metadataextractorObject");
    MEDIA_LOGI("0x%{public}06" PRIXPTR " OH_AVMetadataExtractor_Create", FAKE_POINTER(metadataextractorObj));

    return metadataextractorObj;
}

OH_AVErrCode OH_AVMetadataExtractor_SetFDSource(OH_AVMetadataExtractor* extractor, int32_t fd, int64_t offset,
    int64_t size)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "Input extractor is nullptr!");
    struct MetadataExtractorObject* metadataextractorObj = reinterpret_cast<MetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(metadataextractorObj->avmetadatahelper_ != nullptr, AV_ERR_INVALID_VAL,
        "Avmetadatahelper_ is null");

    CHECK_AND_RETURN_RET_LOG(fd >= 0, AV_ERR_INVALID_VAL, "Fd is invalid");
    int32_t ret = metadataextractorObj->avmetadatahelper_->SetSource(fd, offset, size);
    CHECK_AND_RETURN_RET_LOG(ret == MSERR_OK, AV_ERR_UNKNOWN, "Avmetadatahelper_ setFdSource failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMetadataExtractor_FetchMetadata(OH_AVMetadataExtractor* extractor, OH_AVFormat* avMetadata)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "Input extractor is nullptr");
    struct MetadataExtractorObject* metadataExtractorObj = reinterpret_cast<MetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(metadataExtractorObj->avmetadatahelper_ != nullptr, AV_ERR_INVALID_VAL,
        "Avmetadatahelper_ is null");

    std::shared_ptr<Meta> metaDataPtr = metadataExtractorObj->avmetadatahelper_->GetAVMetadata();
    CHECK_AND_RETURN_RET_LOG(metaDataPtr != nullptr, AV_ERR_UNKNOWN, "Metadata get failed");

    auto ret = avMetadata->format_.SetMeta(metaDataPtr);
    CHECK_AND_RETURN_RET_LOG(ret, AV_ERR_UNKNOWN, "AvMetadata set failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMetadataExtractor_FetchAlbumCover(OH_AVMetadataExtractor* extractor, OH_PixelmapNative** pixelMap)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "Input extractor is nullptr!");
    struct MetadataExtractorObject* metadataExtractorObj = reinterpret_cast<MetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(metadataExtractorObj->avmetadatahelper_ != nullptr, AV_ERR_INVALID_VAL,
        "Avmetadatahelper_ is null");
    std::shared_ptr<AVSharedMemory> sharedMemPtr = metadataExtractorObj->avmetadatahelper_->FetchArtPicture();
    CHECK_AND_RETURN_RET_LOG(sharedMemPtr != nullptr, AV_ERR_UNKNOWN, "Album cover fetch failed");
    std::shared_ptr<PixelMap> pixelmap = ConvertMemToPixelMap(sharedMemPtr);
    OH_PixelmapNative *pixelmapNative = new OH_PixelmapNative(pixelmap);
    CHECK_AND_RETURN_RET_LOG(pixelmapNative != nullptr, AV_ERR_NO_MEMORY, "PixelMap get error");
    *pixelMap = pixelmapNative;
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMetadataExtractor_FetchCustomInfo(OH_AVMetadataExtractor* extractor, OH_AVFormat* customInfo)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "Input extractor is nullptr");
    struct MetadataExtractorObject* metadataExtractorObj = reinterpret_cast<MetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(metadataExtractorObj->avmetadatahelper_ != nullptr, AV_ERR_INVALID_VAL,
        "Avmetadatahelper_ is null");

    std::shared_ptr<Meta> metaDataPtr = metadataExtractorObj->avmetadatahelper_->GetAVMetadata();
    CHECK_AND_RETURN_RET_LOG(metaDataPtr != nullptr, AV_ERR_UNKNOWN, "Metadata get failed");

    std::shared_ptr<Meta> customInfoData;
    bool ret = metaDataPtr->GetData("customInfo", customInfoData);
    CHECK_AND_RETURN_RET_LOG(ret, AV_ERR_UNKNOWN, "CustomInfo get failed");
    CHECK_AND_RETURN_RET_LOG(customInfoData != nullptr, AV_ERR_UNKNOWN, "CustomInfo is null");

    ret = customInfo->format_.SetMeta(customInfoData);
    CHECK_AND_RETURN_RET_LOG(ret, AV_ERR_UNKNOWN, "CustomInfo set failed");
    return AV_ERR_OK;
}

OH_AVErrCode OH_AVMetadataExtractor_Release(OH_AVMetadataExtractor* extractor)
{
    CHECK_AND_RETURN_RET_LOG(extractor != nullptr, AV_ERR_INVALID_VAL, "Input extractor is nullptr");
    struct MetadataExtractorObject* metadataExtractorObj = reinterpret_cast<MetadataExtractorObject *>(extractor);
    CHECK_AND_RETURN_RET_LOG(metadataExtractorObj->avmetadatahelper_ != nullptr, AV_ERR_INVALID_VAL,
        "Avmetadatahelper_ is null");

    CHECK_AND_RETURN_RET_LOG(!metadataExtractorObj->isReleased_.load(), AV_ERR_OK, "Extractor alreay isReleased");
    metadataExtractorObj->avmetadatahelper_->Release();
    return AV_ERR_OK;
}
