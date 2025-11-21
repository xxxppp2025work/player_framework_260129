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
 * @syscap SystemCapability.Multimedia.Media.AVMediaSource
 * @since 23
 */
typedef struct OH_AVMediaSource OH_AVMediaSource;

/**
 * @brief Define OH_AVMediaSourceLoadingRequest field.
 * 
 * @syscap SystemCapability.Multimedia.Media.AVMediaSourceLoadingRequest
 * @since 23
 */
typedef struct OH_AVMediaSourceLoadingRequest OH_AVMediaSourceLoadingRequest;

/**
 * @brief Define OH_AVHttpHeader field.
 *
 * @syscap SystemCapability.Multimedia.Media.AVHttpHeader
 * @since 23
 */
typedef struct OH_AVHttpHeader OH_AVHttpHeader;

/**
 * @brief Define AVLoadingRequestError enumeration.
 * 
 * @syscap SystemCapability.Multimedia.Media.AVMediaSourceLoadingRequest
 * @since 23
 */
typedef enum AVLoadingRequestError {
    AV_LOADING_ERROR_SUCCESS = 0,
    AV_LOADING_ERROR_NOT_READY = 1,
    AV_LOADING_ERROR_NO_RESOURCE = 2,
    AV_LOADING_ERROR_INVALID_HANDLE =3,
    AV_LOADING_ERROR_ACCESS_DENIED = 4,
    AV_LOADING_ERROR_ACCESS_TIMEOUT = 5,
    AV_LOADING_ERROR_AUTHORIZE_FAILED = 6,
} AVLoadingRequestError;

/**
 * @brief Create an HTTP header object.
 *
 * @syscap SystemCapability.Multimedia.Media.AVHttpHeader
 * @return Function result code.
 *         Pointer to the created OH_AVHttpHeader object if successful.
 *         nullptr if creation fails.
 * @since 23
 */
OH_AVHttpHeader *OH_AVHttpHeader_Create(void);

/**
 * @brief Destroy an HTTP header object.
 *
 * @syscap SystemCapability.Multimedia.Media.AVHttpHeader
 * @param header Pointer to the OH_AVHttpHeader object to destroy.
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if input params is nullptr.
 * @since 23
 */
OH_AVErrCode OH_AVHttpHeader_Destroy(OH_AVHttpHeader *header);

/**
 * @brief Add a record to HTTP header object.
 *
 * @syscap SystemCapability.Multimedia.Media.AVHttpHeader
 * @param header Pointer to the OH_AVHttpHeader object.
 * @param key Key string for the header record.
 * @param context Value string for the header record.
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if input params is nullptr, key/context is empty, or key already exists.
 * @since 23
 */
OH_AVErrCode OH_AVHttpHeader_AddRecord(OH_AVHttpHeader *header, const char *key, const char *context);

/**
 * @brief Get the count of records in HTTP header object.
 *
 * @syscap SystemCapability.Multimedia.Media.AVHttpHeader
 * @param header Pointer to the OH_AVHttpHeader object.
 * @param count Output pointer to receive the number of records.
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if input params is nullptr.
 * @since 23
 */
OH_AVErrCode OH_AVHttpHeader_GetCount(OH_AVHttpHeader *header, int *count);

/**
 * @brief Get a record from HTTP header object by index.
 *
 * @syscap SystemCapability.Multimedia.Media.AVHttpHeader
 * @param header Pointer to the OH_AVHttpHeader object.
 * @param index Index of the record to retrieve.
 * @param key Output pointer to receive the key string (allocated, caller must free).
 * @param value Output pointer to receive the value string (allocated, caller must free).
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if input params is nullptr or index is out of range.
 * @since 23
 */
OH_AVErrCode OH_AVHttpHeader_GetRecord(OH_AVHttpHeader *header, int index, char **key, char **value);

/**
 * @brief Set mime type for mediasource.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMediaSource
 * @param mediasource Pointer to the OH_AVMediaSource object.
 * @param mimetype Mime type string to set.
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if input params is nullptr or mimetype is empty.
 * @since 23
 */
OH_AVErrCode OH_AVMediaSource_SetMimeType(OH_AVMediaSource *mediasource, char *mimetype);

/**
 * @brief Create a mediasource with url and header.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMediaSource
 * @param url URL string for the media source.
 * @param header Pointer to the OH_AVHttpHeader object.
 * @return Function result code.
 *         Pointer to the created OH_AVMediaSource object if successful.
 *         nullptr if creation fails.
 * @since 23
 */
OH_AVMediaSource *OH_AVMediaSource_CreateWithUrl(const char *url, OH_AVHttpHeader *header);

/**
 * @brief Get the url from loading request.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMediaSourceLoadingRequest
 * @param request Pointer to the OH_AVMediaSourceLoadingRequest object.
 * @return Function result code.
 *         A string containing the URL allocated by malloc if successful.
 *         nullptr if request is invalid.
 * @since 23
 */
const char *OH_AVMediaSourceLoadingRequest_GetUrl(OH_AVMediaSourceLoadingRequest *request);

/**
 * @brief Get the HTTP header from loading request.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMediaSourceLoadingRequest
 * @param request Pointer to the OH_AVMediaSourceLoadingRequest object.
 * @return Function result code.
 *         Pointer to the OH_AVHttpHeader object if successful.
 *         nullptr if request is invalid.
 * @since 23
 */
OH_AVHttpHeader *OH_AVMediaSourceLoadingRequest_GetHttpHeader(OH_AVMediaSourceLoadingRequest *request);

/**
 * @brief Respond data for loading request.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMediaSourceLoadingRequest
 * @param request Pointer to the OH_AVMediaSourceLoadingRequest object.
 * @param uuid Unique identifier for the loading request.
 * @param offset Data offset.
 * @param data Pointer to the data buffer.
 * @param dataSize Size of the data buffer.
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if input params are invalid.
 * @since 23
 */
int32_t OH_AVMediaSourceLoadingRequest_RespondData(
    OH_AVMediaSourceLoadingRequest *request, int64_t uuid, int64_t offset, const uint8_t *data, uint64_t dataSize);

/**
 * @brief Respond header for loading request.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMediaSourceLoadingRequest
 * @param request Pointer to the OH_AVMediaSourceLoadingRequest object.
 * @param uuid Unique identifier for the loading request.
 * @param header Pointer to the OH_AVHttpHeader object containing response headers.
 * @param redirectUrl Optional redirect URL string.
 * @return Function result code.
 *         None.
 * @since 23
 */
void OH_AVMediaSourceLoadingRequest_RespondHeader(
    OH_AVMediaSourceLoadingRequest *request, int64_t uuid, OH_AVHttpHeader *header, const char *redirectUrl);

/**
 * @brief Finish loading for loading request.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMediaSourceLoadingRequest
 * @param request Pointer to the OH_AVMediaSourceLoadingRequest object.
 * @param uuid Unique identifier for the loading request.
 * @param error Error code indicating the result of the loading request.
 * @return Function result code.
 *         None.
 * @since 23
 */
void OH_AVMediaSourceLoadingRequest_FinishLoading(
    OH_AVMediaSourceLoadingRequest *request, int64_t uuid, AVLoadingRequestError error);

#ifdef __cplusplus
}
#endif

#endif // MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMEDIA_SOURCE_H
