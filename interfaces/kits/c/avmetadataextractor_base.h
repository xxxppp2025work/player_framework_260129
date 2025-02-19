#ifndef MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMETADATAEXTRACTOR_BASE_H
#define MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMETADATAEXTRACTOR_BASE_H

#include <stdint.h>
#include "native_avformat.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialization of avmetadataextractor
 * @syscap SystemCapability.Multimedia.Media.AVMetadataExtractor
 * @since 14
 * @version 1.0
 */
typedef struct OH_AVMetadataExtractor OH_AVMetadataExtractor;

/* Album title */
extern const char* _CH_METADATA_ALBUM;

/* Album artist name */
extern const char* _CH_METADATA_ALBUM_ARTIST;

/* Source artist name */
extern const char* _CH_METADATA_ARTIST;

/* Source author */
extern const char* _CH_METADATA_AUTHOR;

/* Source creation date and time */
extern const char* _CH_METADATA_DATE_TIME;

/* Source creation date and time (standard format) */
extern const char* _CH_METADATA_DATE_TIME_FORMAT;

/* Composer */
extern const char* _CH_METADATA_COMPOSER;

/* Source duration */
extern const char* _CH_METADATA_DURATION;

/* Genre */
extern const char* _CH_METADATA_GENRE;

/* Whether the source contains audio tracks */
extern const char* _CH_METADATA_HAS_AUDIO;

/* Whether the source contains video tracks */
extern const char* _CH_METADATA_HAS_VIDEO;

/* MIME type of the source */
extern const char* _CH_METADATA_MIME_TYPE;

/* Number of tracks */
extern const char* _CH_METADATA_TRACK_COUNTS;

/* Audio sample rate */
extern const char* _CH_METADATA_SAMPLE_RATE;

/* Source title */
extern const char* _CH_METADATA_TITLE;

/* Video frame height */
extern const char* _CH_METADATA_VIDEO_HEIGHT;

/* Video frame width */
extern const char* _CH_METADATA_VIDEO_WIDTH;

/* Video rotation angle */
extern const char* _CH_METADATA_VIDEO_ORIENTATION;

/* Whether the video is HDR vivid */
extern const char* _CH_METADATA_VIDEO_IS_HDR_VIVID;

/* Location information - longitude */
extern const char* _CH_METADATA_LOCATION_LONGITUDE;

/* Location information - latitude */
extern const char* _CH_METADATA_LOCATION_LATITUDE;

#ifdef __cplusplus
}
#endif
#endif // MULTIMEDIA_PLAYER_FRAMEWORK_NATIVE_AVMETADATAEXTRACTOR_BASH_H