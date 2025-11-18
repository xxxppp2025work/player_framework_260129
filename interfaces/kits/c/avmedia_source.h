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

/**
 * @addtogroup AVImageGenerator
 * @{
 *
 * @brief Provides APIs for generating an image at the specific time from a video resource.
 *
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 16
 */

/**
 * @file avimage_generator.h
 *
 * @brief Defines the avimage generator APIs. Uses the Native APIs provided by Media AVImageGenerator
 *        to get an image at the specific time from a video resource.
 *
 * @kit MediaKit
 * @library libavimage_generator.so
 * @since 16
 */

#ifndef MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMEDIA_SOURCE_H
#define MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMEDIA_SOURCE_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "native_averrors.h"
#include "avmedia_source_base.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Define OH_AVMediaSource field.
 *
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 16
 */
typedef struct OH_AVMediaSource OH_AVMediaSource;

/**
 * @brief Define OH_AVHttpHeader field.
 *
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 16
 */
typedef struct OH_AVHttpHeader OH_AVHttpHeader;

/**
 * @brief Create an HTTP header object.
 *
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 16
 */
OH_AVHttpHeader *OH_AVHttpHeader_Create();

/**
 * @brief Destroy an HTTP header object.
 *
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 16
 */
OH_AVErrCode OH_AVHttpHeader_Destroy(OH_AVHttpHeader *header);

/**
 * @brief Add a record to HTTP header object.
 *
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 16
 */
OH_AVErrCode OH_AVHttpHeader_AddRecord(OH_AVHttpHeader *header, const char *key, const char *context);

/**
 * @brief Get the count of records in HTTP header object.
 * 
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 16
 */
OH_AVErrCode OH_AVHttpHeader_GetCount(OH_AVHttpHeader *header, int *count);

/**
 * @brief Get a record from HTTP header object by index.
 * 
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 16
 */
OH_AVErrCode OH_AVHttpHeader_GetRecord(OH_AVHttpHeader *header, int index, char **key, char **value);

#ifdef __cplusplus
}
#endif

#endif // MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMEDIA_SOURCE_H