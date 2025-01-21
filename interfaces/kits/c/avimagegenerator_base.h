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
 * @file avimagegenerator_base.h
 *
 * @brief Defines the structure and enumeration for Media AVImageGenerator.
 *
 * @kit MediaKit
 * @library libavimagegenerator.so
 * @since 14
 * @version 1.0
 */
 
#ifndef MULTIMEDIA_PLAYER_FRAMEWORK_AVIMAGEGENERATOR_BASH_H
#define MULTIMEDIA_PLAYER_FRAMEWORK_AVIMAGEGENERATOR_BASH_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialization of avimagegenerator
 * @syscap SystemCapability.Multimedia.Media.AVImageGenerator
 * @since 14
 * @version 1.0
 */
typedef struct OH_AVImageGenerator OH_AVImageGenerator;

/**
 * @brief Enumerates avimage's query option.
 */
typedef enum OH_AVImageQueryOptions {
   /**
    * This option is used to fetch a key frame from the given media
    * resource that is located right after or at the given time.
    */
    AV_IMAGE_QUERY_NEXT_SYNC = 0,

    /**
     * This option is used to fetch a key frame from the given media
     * resource that is located right before or at the given time.
     */
    AV_IMAGE_QUERY_PREVIOUS_SYNC = 1,

    /**
     * This option is used to fetch a key frame from the given media
     * resource that is located closest to or at the given time.
     */
    AV_IMAGE_QUERY_CLOSEST_SYNC = 2,

    /**
     * This option is used to fetch a frame (maybe not keyframe) from
     * the given media resource that is located closest to or at the given time.
     */
    AV_IMAGE_QUERY_CLOSEST = 3
} OH_AVImageQueryOptions;

#ifdef __cplusplus
}
#endif
#endif // MULTIMEDIA_PLAYER_FRAMEWORK_AVIMAGEGENERATOR_BASH_H