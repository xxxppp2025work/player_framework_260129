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

 /**
 * @addtogroup AVImageGenerator
 * @{
 *
 * @brief Creates an instance of OH_AVImageGenerator for image generation from media sources
 *
 * @Syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 14
 * @version 1.0
 */
 
/**
 * @file avimagegenerator.h
 *
 * @brief Defines the function to create an OH_AVImageGenerator instance.
 *
 * @kit MediaKit
 * @library libavimagegenerator.so
 * @since 14
 * @version 1.0
 */

#ifndef NATIVE_AVIMAGEGENERATOR_H
#define NATIVE_AVIMAGEGENERATOR_H

#include "avimagegenerator_base.h"
#include "native_averrors.h"
#include "pixelmap_native.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates an instance of OH_AVImageGenerator.
 *
 * This function initializes and returns a new instance of the OH_AVImageGenerator class,
 * which can be used to generate image frames from multimedia content.
 *
 * @syscap SystemCapability.Multimedia.Media.AVPlayer
 * 
 * @return Returns a pointer to the newly created OH_AVImageGenerator instance on success.
 *         Returns NULL if the creation fails due to insufficient resources or other errors.
 *
 * @since 14
 */
OH_AVImageGenerator* OH_AVImageGenerator_Create();

/**
 * @brief Sets the file descriptor source for the OH_AVImageGenerator.
 *
 * This function sets the file descriptor (FD), offset, and size to be used by the OH_AVImageGenerator
 * for reading multimedia content. It is useful when you want to specify a part of a file or stream
 * from which frames should be generated.
 *
 * @syscap SystemCapability.Multimedia.Media.AVPlayer
 *
 * @param generator Pointer to an OH_AVImageGenerator instance.
 * @param fd The file descriptor of the source file or stream.
 * @param offset The byte offset within the file or stream from where to start reading.
 * @param size The number of bytes to read from the file or stream.
 *
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if input parameters are invalid, such as null generator, invalid fd, offset,
 *          or size.
 * @since 14
 */
OH_AVErrCode OH_AVImageGenerator_SetFDSource(OH_AVImageGenerator* generator, int32_t fd, int64_t offset,
    int64_t size);

/**
 * @brief Fetches a frame from the multimedia content based on the specified time.
 *
 * This function retrieves a frame from the multimedia content managed by the OH_AVImageGenerator instance,
 * according to the provided timestamp and query options. The retrieved frame is stored in the given pixel map.
 *
 * @syscap SystemCapability.Multimedia.Media.AVPlayer
 *
 * @param generator Pointer to an OH_AVImageGenerator instance that manages the multimedia content.
 * @param timeUs The timestamp in microseconds indicating the point in time from which to fetch the frame.
 * @param options An OH_AVImageQueryOptions value specifying how to handle the frame fetching, e.g., closest sync point.
 * @param pixelMap Pointer to an OH_PixelmapNative instance where the fetched frame will be stored.
 *
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if any of the input parameters are invalid, such as null generator, pixelMap, 
 * or unsupported options.
 *
 * @since 14
 */     
OH_AVErrCode OH_AVImageGenerator_FetchFrameByTime(OH_AVImageGenerator* generator, int64_t timeUs,
    OH_AVImageQueryOptions options, OH_PixelmapNative** pixelMap);

/**
 * @brief Releases the resources associated with an OH_AVImageGenerator instance.
 *
 * This function releases all resources held by the specified OH_AVImageGenerator instance,
 * including any memory or file descriptors that were allocated during its lifetime.
 * After calling this function, the generator instance should no longer be used.
 *
 * @syscap SystemCapability.Multimedia.Media.AVPlayer
 *
 * @param generator Pointer to an OH_AVImageGenerator instance to release.
 *
 * @return Function result code.
 *         {@link AV_ERR_OK} if the execution is successful.
 *         {@link AV_ERR_INVALID_VAL} if the input generator pointer is null.
 *
 * @since 14
 */
OH_AVErrCode OH_AVImageGenerator_Release(OH_AVImageGenerator* generator);

#ifdef __cplusplus
}
#endif
#endif
