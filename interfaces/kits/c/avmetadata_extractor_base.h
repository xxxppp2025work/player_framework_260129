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
 * @addtogroup AVMetadataExtractor
 * @{
 *
 * @brief Provides APIs of metadata capability for Media Source.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */

/**
 * @file avmetadata_extractor_base.h
 *
 * @brief Defines the structure and enumeration for AVMetadataExtractor.
 *
 * @kit MediaKit
 * @library libavmetadata_extractor.so
 * @since 16
 */

#ifndef MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMETADATA_EXTRACTOR_BASE_H
#define MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMETADATA_EXTRACTOR_BASE_H

#include <stdint.h>

#include "native_avformat.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Key to get the album title of the media source, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_ALBUM = "album";

/**
 * @brief Key to get the album performer or artist associated, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_ALBUM_ARTIST = "albumArtist";

/**
 * @brief Key to get the artist name, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_ARTIST = "artist";

/**
 * @brief Key to get the author name, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_AUTHOR = "author";

/**
 * @brief Key to get the created time of the media source, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_DATE_TIME = "dateTime";

/**
 * @brief Key to get the created or modified time with the specific date format, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_DATE_TIME_FORMAT = "dateTimeFormat";

/**
 * @brief Key to get the composer of the media source, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_COMPOSER = "composer";

/**
 * @brief Key to get the playback duration of the media source, value type is int64_t, value unit is millisecond (ms).
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_DURATION = "duration";

/**
 * @brief Key to get the content type or genre, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_GENRE = "genre";

/**
 * @brief Key to get the value whether the media resource contains audio content,
 *        value type is int32_t. 1 means true and 0 means false.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_HAS_AUDIO = "hasAudio";

/**
 * @brief Key to get the value whether the media resource contains video content,
 *        value type is int32_t. 1 means true and 0 means false.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_HAS_VIDEO = "hasVideo";

/**
 * @brief Key to get the mime type of the media source, value type is const char*.
 *        Some example mime types include: "video/mp4", "audio/mp4", "audio/amr-wb".
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_MIME_TYPE = "mimeType";

/**
 * @brief Key to get the number of tracks, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_TRACK_COUNT = "trackCount";

/**
 * @brief Key to get the number of tracks in the track description, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_TRACK_COUNT = "track_count";

/**
 * @brief Key to get the rotation angle of the video track, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_ROTATION = "rotation_angle";

/**
 * @brief Key to get the audio sample format, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_AUDIO_SAMPLE_FORMAT = "audio_sample_format";

/**
 * @brief Key to get the language code of the track, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_LANGUAGE = "language";

/**
 * @brief Key to get the codec MIME type of the track, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_CODEC_MIME = "codec_mime";

/**
 * @brief Key to get the track type, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_TRACK_TYPE = "track_type";

/**
 * @brief Key to get the bitrate of the track, value type is int64_t, value unit is bits per second (bps).
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_BITRATE = "bitrate";

/**
 * @brief Key to get the frame rate of the video track, value type is double, value unit is frames per second (fps).
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_FRAME_RATE = "frame_rate";

/**
 * @brief Key to get the audio channel count, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_AUD_CHANNEL_COUNT = "channel_count";

/**
 * @brief Key to get the audio sample rate, value type is int32_t, value unit is Hz.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_AUD_SAMPLE_RATE = "sample_rate";

/**
 * @brief Key to get the track index in the media source, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_TRACK_INDEX = "track_index";

/**
 * @brief Key to get the video width, value type is int32_t, value unit is pixels.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_WIDTH = "width";

/**
 * @brief Key to get the video height, value type is int32_t, value unit is pixels.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_HEIGHT = "height";

/**
 * @brief Key to get the video sample aspect ratio (SAR), value type is double.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_MD_KEY_VIDEO_SAR = "video_sar";

/**
 * @brief Key to get the MIME type of the track, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_MINE_TYPE = "mine_type";

/**
 * @brief Key to get the list of referenced track IDs, value type is std::vector<uint32_t>.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_REF_TRACK_IDS = "ref_track_ids";

/**
 * @brief Key to get the track reference type, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_TRACK_REF_TYPE = "track_ref_type";

/**
 * @brief Key to get the audio sample rate, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_SAMPLE_RATE = "sampleRate";

/**
 * @brief Key to get the media source title, value type is const char*.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_TITLE = "title";

/**
 * @brief Key to get the video height if the media contains video, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_VIDEO_HEIGHT = "videoHeight";

/**
 * @brief Key to get the video width if the media contains video, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_VIDEO_WIDTH = "videoWidth";

/**
 * @brief Key to get the video rotation angle, value type is int32_t.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_VIDEO_ORIENTATION = "videoOrientation";

/**
 * @brief Key to get the information whether the video is HDR video, value type is int32_t.
 *        For details of the value, see {@link OH_Core_HdrType} defined in {@link media_types.h}.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_VIDEO_IS_HDR_VIVID = "hdrType";

/**
 * @brief Key to get the latitude value in the geographical location, value type is float.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_LOCATION_LATITUDE = "latitude";

/**
 * @brief Key to get the longitude value in the geographical location, value type is float.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
static const char* OH_AVMETADATA_EXTRACTOR_LOCATION_LONGITUDE = "longitude";

/**
 * @brief Enumerates the frame query options about the relationship between the given time and a frame.
 *
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 16
 */
typedef enum OH_AVMetadataExtractor_QueryOptions {
    /**
     * This option is used to fetch a key frame from the given media
     * resource that is located right after or at the given time.
     */
    OH_AVMETADATA_EXTRACTOR_QUERY_NEXT_SYNC = 0,
    /**
     * This option is used to fetch a key frame from the given media
     * resource that is located right before or at the given time.
     */
    OH_AVMETADATA_EXTRACTOR_QUERY_PREVIOUS_SYNC = 1,
    /**
     * This option is used to fetch a key frame from the given media
     * resource that is located closest to or at the given time.
     */
    OH_AVMETADATA_EXTRACTOR_QUERY_CLOSEST_SYNC = 2,
    /**
     * This option is used to fetch a frame (maybe not keyframe) from
     * the given media resource that is located closest to or at the given time.
     */
    OH_AVMETADATA_EXTRACTOR_QUERY_CLOSEST = 3,
} OH_AVMetadataExtractor_QueryOptions;

#ifdef __cplusplus
}
#endif
#endif // MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMETADATA_EXTRACTOR_BASE_H