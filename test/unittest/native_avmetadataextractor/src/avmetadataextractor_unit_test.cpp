/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <fcntl.h>
#include "avmetadata_extractor.h"
#include "avmetadata_extractor_base.h"
#include "avmetadataextractor_unit_test.h"
#include "native_player_magic.h"
#include "native_mfmagic.h"
#include "gtest/gtest.h"
#include "media_errors.h"

#include "pixel_map.h"
#include "pixelmap_native_impl.h"

using namespace std;
using namespace OHOS;
using namespace OHOS::Media;
using namespace testing::ext;

#define ALC "/data/test/MP3_SURFACE.mp3"
#define MD "/data/test/ChineseColor_H264_AAC_480p_15fps.mp4"
#define LOC "/data/test/camera_info_parser.mp4"

void NativeMetadataExtractorUnitTest::SetUpTestCase(void) {}

void NativeMetadataExtractorUnitTest::TearDownTestCase(void) {}

void NativeMetadataExtractorUnitTest::SetUp(void) {}

void NativeMetadataExtractorUnitTest::TearDown(void) {}

/**
 * @tc.name: AVMetadataExtractor_Create_0100
 * @tc.desc: Test create a metadata extractor object
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_Create_0100, Level2)
{
    OH_AVMetadataExtractor* metadataextractor = nullptr;
    metadataextractor = OH_AVMetadataExtractor_Create();

    ASSERT_NE(nullptr, metadataextractor);
    OH_AVMetadataExtractor_Release(metadataextractor);
}

/**
 * @tc.name: AVMetadataExtractor_SetFDSource_0100
 * @tc.desc: Test set up a data source
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_SetFDSource_0100, Level2)
{
    OH_AVMetadataExtractor* metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t offset = 0;
    int64_t size = -1;

    int32_t ret = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, size);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, ret);
    OH_AVMetadataExtractor_Release(metadataextractor);
}

/**
 * @tc.name: AVMetadataExtractor_FetchMetadata_0100
 * @tc.desc: Test get metadata
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_FetchMetadata_0100, TestSize.Level2)
{
    OH_AVMetadataExtractor* metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    OH_AVFormat* avMetadata = OH_AVFormat_Create();

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t offset = 0;
    int64_t size = -1;

    int32_t ret = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, size);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, ret);
    

    ret = OH_AVMetadataExtractor_FetchMetadata(metadataextractor, avMetadata);
    EXPECT_EQ(AV_ERR_OK, ret);

    OH_AVMetadataExtractor_Release(metadataextractor);
    OH_AVFormat_Destroy(avMetadata);
}

/**
 * @tc.name: AVMetadataExtractor_FetchMetadata_0200
 * @tc.desc: Test get metadata
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_FetchMetadata_0200, TestSize.Level2)
{
    OH_AVMetadataExtractor* metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    OH_AVFormat* avMetadata = OH_AVFormat_Create();

    int32_t fd = open(LOC, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t offset = 0;
    int64_t size = -1;

    int32_t ret = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, size);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, ret);
    

    ret = OH_AVMetadataExtractor_FetchMetadata(metadataextractor, avMetadata);
    EXPECT_EQ(AV_ERR_OK, ret);

    OH_AVMetadataExtractor_Release(metadataextractor);
    OH_AVFormat_Destroy(avMetadata);
}

/**
 * @tc.name: AVMetadataExtractor_FetchAlbumCover_0100
 * @tc.desc: Test get the albumCover
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_FetchAlbumCover_0100, TestSize.Level2)
{
    OH_AVMetadataExtractor* metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(ALC, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t offset = 0;
    int64_t size = -1;
    int32_t ret = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, size);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, ret);

    OH_PixelmapNative* pixelmapNative = nullptr;

    ret = OH_AVMetadataExtractor_FetchAlbumCover(metadataextractor, &pixelmapNative);
    EXPECT_EQ(AV_ERR_OK, ret);
    OH_AVMetadataExtractor_Release(metadataextractor);
    OH_PixelmapNative_Release(pixelmapNative);
}

/**
 * @tc.name: AVMetadataExtractor_Release_0100
 * @tc.desc: Test release the metadata extractor object
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_Release_0100, TestSize.Level2)
{
    OH_AVMetadataExtractor* metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    OH_AVErrCode ret = OH_AVMetadataExtractor_Release(metadataextractor);
    EXPECT_EQ(AV_ERR_OK, ret);
}

/**
 * @tc.number    : AVMetadataExtractor_FetchFrameByTime_0100
 * @tc.name      : FetchFrameByTime_WithValidSourceAndParams
 * @tc.desc      : Set FD source and fetch a frame at timeUs using valid output params.
 * @tc.type      : FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_FetchFrameByTime_0100, Level2)
{
    auto metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;

    auto re = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    int64_t timeUs = 100;
    OH_PixelmapNative* pixelMap = nullptr;

    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    auto err = OH_AVMetadataExtractor_OutputParams_SetSize(pixelMapParams, 100, 100);

    auto result = OH_AVMetadataExtractor_FetchFrameByTime(metadataextractor, timeUs,
        OH_AVMetadataExtractor_QueryOptions::OH_AVMETADATA_EXTRACTOR_QUERY_NEXT_SYNC, pixelMapParams, &pixelMap);
    EXPECT_EQ(AV_ERR_OK, result);
    EXPECT_NE(nullptr, pixelMap);

    auto err1 = OH_PixelmapNative_Release(pixelMap);
    EXPECT_EQ(IMAGE_SUCCESS, err1);
    err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
    auto res = OH_AVMetadataExtractor_Release(metadataextractor);
    ASSERT_EQ(AV_ERR_OK, res);
}

/**
 * @tc.number    : AVMetadataExtractor_FetchFrameByTime_0200
 * @tc.name      : FetchFrameByTime_NullExtractor
 * @tc.desc      : Call FetchFrameByTime with a null extractor.
 * @tc.type      : FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_FetchFrameByTime_0200, Level2)
{
    int64_t timeUs = 100;
    OH_PixelmapNative* pixelMap = nullptr;

    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    auto err = OH_AVMetadataExtractor_OutputParams_SetSize(pixelMapParams, 100, 100);

    auto result = OH_AVMetadataExtractor_FetchFrameByTime(nullptr, timeUs,
        OH_AVMetadataExtractor_QueryOptions::OH_AVMETADATA_EXTRACTOR_QUERY_NEXT_SYNC, pixelMapParams, &pixelMap);
    EXPECT_EQ(AV_ERR_INVALID_VAL, result);
    EXPECT_EQ(nullptr, pixelMap);

    err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
}

/**
 * @tc.number    : AVMetadataExtractor_FetchFrameByTime_0300
 * @tc.name      : FetchFrameByTime_OutputSizeZero
 * @tc.desc      : Set FD source and call FetchFrameByTime with output size (0,0).
 * @tc.type      : FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_FetchFrameByTime_0300, Level2)
{
    auto metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;

    auto re = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    int64_t timeUs = 100;
    OH_PixelmapNative* pixelMap = nullptr;

    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    auto err = OH_AVMetadataExtractor_OutputParams_SetSize(pixelMapParams, 0, 0);

    auto result = OH_AVMetadataExtractor_FetchFrameByTime(metadataextractor, timeUs,
        OH_AVMetadataExtractor_QueryOptions::OH_AVMETADATA_EXTRACTOR_QUERY_NEXT_SYNC, pixelMapParams, &pixelMap);
    EXPECT_EQ(AV_ERR_OK, result);
    EXPECT_NE(nullptr, pixelMap);

    err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
    auto res = OH_AVMetadataExtractor_Release(metadataextractor);
    ASSERT_EQ(AV_ERR_OK, res);
}

/**
 * @tc.number    : AVMetadataExtractor_FetchFrameByTime_0400
 * @tc.name      : FetchFrameByTime_InvalidTime
 * @tc.desc      : Set FD source and call FetchFrameByTime with invalid timeUs (-1).
 * @tc.type      : FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_FetchFrameByTime_0400, Level2)
{
    auto metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;

    auto re = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    int64_t timeUs = -1;
    OH_PixelmapNative* pixelMap = nullptr;

    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    auto err = OH_AVMetadataExtractor_OutputParams_SetSize(pixelMapParams, 100, 100);

    auto result = OH_AVMetadataExtractor_FetchFrameByTime(metadataextractor, timeUs,
        OH_AVMetadataExtractor_QueryOptions::OH_AVMETADATA_EXTRACTOR_QUERY_NEXT_SYNC, pixelMapParams, &pixelMap);
    EXPECT_EQ(AV_ERR_INVALID_VAL, result);
    EXPECT_EQ(nullptr, pixelMap);

    err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
    auto res = OH_AVMetadataExtractor_Release(metadataextractor);
    ASSERT_EQ(AV_ERR_OK, res);
}

/**
 * @tc.number    : AVMetadataExtractor_FetchFrameByTime_0500
 * @tc.name      : FetchFrameByTime_NullPixelMapOut
 * @tc.desc      : Set FD source and valid output params but pass null pixel map output pointer.
 * @tc.type      : FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_FetchFrameByTime_0500, Level2)
{
    auto metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;

    auto re = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    int64_t timeUs = 100;

    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    auto err = OH_AVMetadataExtractor_OutputParams_SetSize(pixelMapParams, 100, 100);

    auto result = OH_AVMetadataExtractor_FetchFrameByTime(metadataextractor, timeUs,
        OH_AVMetadataExtractor_QueryOptions::OH_AVMETADATA_EXTRACTOR_QUERY_NEXT_SYNC, pixelMapParams, nullptr);
    EXPECT_EQ(AV_ERR_INVALID_VAL, result);

    err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
    auto res = OH_AVMetadataExtractor_Release(metadataextractor);
    ASSERT_EQ(AV_ERR_OK, res);
}

/**
 * @tc.name: AVMetadataExtractor_GetTrackDescription_0100
 * @tc.desc: Set FD source and get track description at index 0.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_GetTrackDescription_0100, TestSize.Level2)
{
    auto metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;

    auto re = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);
    int32_t index = 0;

    OH_AVFormat* trackDesc = OH_AVMetadataExtractor_GetTrackDescription(metadataextractor, index);
    EXPECT_NE(nullptr, trackDesc);

    if (trackDesc != nullptr) {
        OH_AVFormat_Destroy(trackDesc);
    }
    auto res = OH_AVMetadataExtractor_Release(metadataextractor);
    ASSERT_EQ(AV_ERR_OK, res);
}

/**
 * @tc.name: AVMetadataExtractor_GetTrackDescription_0200
 * @tc.desc: Set FD source and request track description with out-of-range index.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_GetTrackDescription_0200, TestSize.Level2)
{
    auto metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;

    auto re = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);
    int32_t index = 100;

    OH_AVFormat* trackDesc = OH_AVMetadataExtractor_GetTrackDescription(metadataextractor, index);
    EXPECT_EQ(nullptr, trackDesc);

    auto res = OH_AVMetadataExtractor_Release(metadataextractor);
    ASSERT_EQ(AV_ERR_OK, res);
}

/**
 * @tc.name: AVMetadataExtractor_GetTrackDescription_0300
 * @tc.desc: Call GetTrackDescription with a null extractor.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_GetTrackDescription_0300, TestSize.Level2)
{
    OH_AVMetadataExtractor* metadataextractor = nullptr;
    int32_t index = 0;

    OH_AVFormat* trackDesc = OH_AVMetadataExtractor_GetTrackDescription(metadataextractor, index);
    EXPECT_EQ(nullptr, trackDesc);
}

/**
 * @tc.name: OH_AVMetadataExtractor_GetCustomInfo_0100
 * @tc.desc: Set FD source and retrieve custom metadata info.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, OH_AVMetadataExtractor_GetCustomInfo_0100, TestSize.Level2)
{
    auto metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;

    auto re = OH_AVMetadataExtractor_SetFDSource(metadataextractor, fd, offset, fileSize);
    close(fd);
    EXPECT_EQ(AV_ERR_OK, re);

    OH_AVFormat* trackDesc = OH_AVMetadataExtractor_GetCustomInfo(metadataextractor);
    EXPECT_NE(nullptr, trackDesc);

    if (trackDesc != nullptr) {
        OH_AVFormat_Destroy(trackDesc);
    }
    auto res = OH_AVMetadataExtractor_Release(metadataextractor);
    ASSERT_EQ(AV_ERR_OK, res);
}

/**
 * @tc.name: OH_AVMetadataExtractor_GetCustomInfo_0200
 * @tc.desc: Call GetCustomInfo with a null extractor.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, OH_AVMetadataExtractor_GetCustomInfo_0200, TestSize.Level2)
{
    OH_AVMetadataExtractor* metadataextractor = nullptr;

    OH_AVFormat* trackDesc = OH_AVMetadataExtractor_GetCustomInfo(metadataextractor);
    EXPECT_EQ(nullptr, trackDesc);
}

/**
 * @tc.name: OH_AVMetadataExtractor_OutputParams_Create_Destroy_0100
 * @tc.desc: Create and destroy OH_AVMetadataExtractor_OutputParams.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, OH_AVMetadataExtractor_OutputParams_Destroy_0100, TestSize.Level2)
{
    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    EXPECT_NE(pixelMapParams, nullptr);
    auto err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
}

/**
 * @tc.name: OH_AVMetadataExtractor_OutputParams_Create_Destroy_0200
 * @tc.desc: Destroy OH_AVMetadataExtractor_OutputParams with null pointer.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, OH_AVMetadataExtractor_OutputParams_Destroy_0200, TestSize.Level2)
{
    OH_AVMetadataExtractor_OutputParams* pixelMapParams = nullptr;
    auto err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_INVALID_VAL, err);
}

/**
 * @tc.name: AVMetadataExtractor_OutputParams_SetSize_0100
 * @tc.desc: Set output size to (0,0).
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_OutputParams_SetSize_0100, TestSize.Level2)
{
    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    auto err = OH_AVMetadataExtractor_OutputParams_SetSize(pixelMapParams, 0, 0);
    EXPECT_EQ(AV_ERR_OK, err);
    err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
}

/**
 * @tc.name: AVMetadataExtractor_OutputParams_SetSize_0200
 * @tc.desc: Set output size to (100,100).
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_OutputParams_SetSize_0200, TestSize.Level2)
{
    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    auto err = OH_AVMetadataExtractor_OutputParams_SetSize(pixelMapParams, 100, 100);
    EXPECT_EQ(AV_ERR_OK, err);
    err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
}

/**
 * @tc.name: AVMetadataExtractor_OutputParams_SetSize_0300
 * @tc.desc: Set output size to (-1,-1).
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_OutputParams_SetSize_0300, TestSize.Level2)
{
    auto pixelMapParams = OH_AVMetadataExtractor_OutputParams_Create();
    auto err = OH_AVMetadataExtractor_OutputParams_SetSize(pixelMapParams, -1, -1);
    EXPECT_EQ(AV_ERR_OK, err);
    err = OH_AVMetadataExtractor_OutputParams_Destroy(pixelMapParams);
    EXPECT_EQ(AV_ERR_OK, err);
}

/**
 * @tc.name: AVMetadataExtractor_Keys_0100
 * @tc.desc: Verify predefined metadata key string constants match expected literal values.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, AVMetadataExtractor_Keys_0100, TestSize.Level2)
{
    const char * key1 = OH_MD_KEY_TRACK_COUNT;
    EXPECT_EQ(key1, "track_count");
    const char * key2 = OH_MD_KEY_ROTATION;
    EXPECT_EQ(key2, "rotation_angle");
    const char * key3 = OH_MD_KEY_AUDIO_SAMPLE_FORMAT;
    EXPECT_EQ(key3, "audio_sample_format");
    const char * key4 = OH_MD_KEY_LANGUAGE;
    EXPECT_EQ(key4, "language");
    const char * key5 = OH_MD_KEY_CODEC_MIME;
    EXPECT_EQ(key5, "codec_mime");
    const char * key6 = OH_MD_KEY_TRACK_TYPE;
    EXPECT_EQ(key6, "track_type");
    const char * key7 = OH_MD_KEY_BITRATE;
    EXPECT_EQ(key7, "bitrate");
    const char * key8 = OH_MD_KEY_FRAME_RATE;
    EXPECT_EQ(key8, "frame_rate");
    const char * key9 = OH_MD_KEY_AUD_CHANNEL_COUNT;
    EXPECT_EQ(key9, "channel_count");
    const char * key10 = OH_MD_KEY_AUD_SAMPLE_RATE;
    EXPECT_EQ(key10, "sample_rate");
    const char * key11 = OH_AVMETADATA_EXTRACTOR_TRACK_INDEX;
    EXPECT_EQ(key11, "track_index");
    const char * key12 = OH_MD_KEY_WIDTH;
    EXPECT_EQ(key12, "width");
    const char * key13 = OH_MD_KEY_HEIGHT;
    EXPECT_EQ(key13, "height");
    const char * key14 = OH_MD_KEY_VIDEO_SAR;
    EXPECT_EQ(key14, "video_sar");
    const char * key15 = OH_AVMETADATA_EXTRACTOR_MIME_TYPE;
    EXPECT_EQ(key15, "mimeType");
    const char * key16 = OH_AVMETADATA_EXTRACTOR_REF_TRACK_IDS;
    EXPECT_EQ(key16, "ref_track_ids");
    const char * key17 = OH_AVMETADATA_EXTRACTOR_TRACK_REF_TYPE;
    EXPECT_EQ(key17, "track_ref_type");
}

/**
 * @tc.name: OH_AVMetadataExtractor_SetMediaSource_0100
 * @tc.desc: Set media source created with fd into metadata extractor.
 * @tc.type: FUNC
 */
HWTEST_F(NativeMetadataExtractorUnitTest, OH_AVMetadataExtractor_SetMediaSource_0100, TestSize.Level2)
{
    auto metadataextractor = OH_AVMetadataExtractor_Create();
    ASSERT_NE(nullptr, metadataextractor);

    int32_t fd = open(MD, O_RDONLY);
    ASSERT_GT(fd, 0);
    int64_t fileSize = -1;
    int64_t offset = 0;

    auto mediaSource = OH_AVMediaSource_CreateWithFd(fd, offset, fileSize);
    ASSERT_NE(nullptr, mediaSource);

    auto res = OH_AVMetadataExtractor_SetMediaSource(metadataextractor, mediaSource);
    EXPECT_EQ(AV_ERR_OK, res);

    close(fd);
    auto res = OH_AVMetadataExtractor_Release(metadataextractor);
    ASSERT_EQ(AV_ERR_OK, res);
}
