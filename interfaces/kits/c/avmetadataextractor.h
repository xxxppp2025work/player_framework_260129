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
#ifndef MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMETADATAEXTRACTOR_H
#define MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMETADATAEXTRACTOR_H

#include <stdint.h>
#include <stdio.h>
#include "native_averrors.h"
#include "avmetadataextractor_base.h"
#include "pixelmap_native.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates a new metadata extractor instance.
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @return Returns a pointer to the newly created OH_AVMetadataExtractor instance.
 * @since 14
 */
OH_AVMetadataExtractor* OH_AVMetadataExtractor_Create(void);

/**
 * @brief Sets the file descriptor source for the metadata extractor.
 * @param extractor Pointer to an OH_AVMetadataExtractor instance.
 * @param fd File descriptor of the media file.
 * @param offset Offset in the file where the media data starts.
 * @param size Size of the media data in bytes.
 * @return Returns
 *         {@link AV_ERR_OK} if the source is set successfully; returns an error code defined
 *         {@link AV_ERR_INVALID_VAL} if input extractor is empty or fd is empty or offset is empty or customInfo is invalid
 * @since 14
 */
OH_AVErrCode OH_AVMetadataExtractor_SetFDSource(OH_AVMetadataExtractor* extractor, int32_t fd, int64_t offset,
    int64_t size);

/**
 * @brief Fetches metadata from the media file.
 * @param extractor Pointer to an OH_AVMetadataExtractor instance.
 * @param avMetadata Pointer to an OH_AVFormat structure where the metadata will be stored.
 * @return Returns
 *         {@link AV_ERR_OK} if the metadata is fetched successfully; returns an error code defined
 *         {@link AV_ERR_INVALID_VAL} if input extractor is empty or customInfo is invalid
 * @since 14
 */
OH_AVErrCode OH_AVMetadataExtractor_FetchMetadata(OH_AVMetadataExtractor* extractor, OH_AVFormat* avMetadata);

/**
 * @brief Releases the resources associated with the metadata extractor.
 * @param extractor Pointer to an OH_AVMetadataExtractor instance.
 * @return Returns
 *         {@link AV_ERR_OK} if the resources are released successfully; returns an error code defined
 *         {@link AV_ERR_INVALID_VAL} if input extractor is empty
 * @since 14
 */
OH_AVErrCode OH_AVMetadataExtractor_Release(OH_AVMetadataExtractor* extractor);

/**
 * @brief Fetches album cover image from the media file.
 * @param extractor Pointer to an OH_AVMetadataExtractor instance.
 * @param pixelMap Pointer to an OH_PixelmapNative instance where the album cover will be stored.
 * @return Returns
 *         {@link AV_ERR_OK} if the album cover is fetched successfully; returns an error code defined
 *         {@link AV_ERR_INVALID_VAL} if input extractor is empty or pixelMap is invalid
 * @since 14
 */
OH_AVErrCode OH_AVMetadataExtractor_FetchAlbumCover(OH_AVMetadataExtractor* extractor, OH_PixelmapNative** pixelMap);

/**
 * @brief Fetches custom information from the media file.
 * @param extractor Pointer to an OH_AVMetadataExtractor instance.
 * @param customInfo Pointer to an OH_AVFormat structure where the custom information will be stored.
 * @return Returns
 *         {@link AV_ERR_OK} if the custom information is fetched successfully; returns an error code defined
 *         {@link AV_ERR_INVALID_VAL} if input extractor is empty or customInfo is invalid
 * @since 14
 */
OH_AVErrCode OH_AVMetadataExtractor_FetchCustomInfo(OH_AVMetadataExtractor* extractor, OH_AVFormat* customInfo);

#ifdef __cplusplus
}
#endif

#endif