/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_VIDEO_MUXER_H
#define OH_VEF_VIDEO_MUXER_H

#include <native_avcodec_base.h>
#include <native_avmuxer.h>
#include "video_editor.h"
#include "ffrt.h"

namespace OHOS {
namespace Media {
class VideoMuxer {
public:
    VideoMuxer(uint64_t id, int fd);
    ~VideoMuxer();

    VEFError Init(OH_AVOutputFormat format);
    VEFError AddVideoTrack(OH_AVFormat* format);
    VEFError AddAudioTrack(OH_AVFormat* format);
    VEFError Start();
    VEFError Stop();
    VEFError WriteVideoData(OH_AVMemory* data, OH_AVCodecBufferAttr* attr);
    VEFError WriteAudioData(OH_AVMemory* data, OH_AVCodecBufferAttr* attr);

private:
    uint64_t id_ = 0;
    int fd_ = -1;
    std::string logTag_ = "";
    int32_t videoTrackId_ = -1;
    int32_t audioTrackId_ = -1;
    OH_AVMuxer* muxer_ = nullptr;
    ffrt::mutex writeFrameMutex_;
};
} // namespace Media
} // namespace OHOS

#endif // OH_VEF_VIDEO_MUXER_H
