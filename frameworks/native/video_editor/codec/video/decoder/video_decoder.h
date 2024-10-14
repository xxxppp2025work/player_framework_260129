/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_VIDEO_DECODER_H
#define OH_VEF_VIDEO_DECODER_H

#include <string>
#include "ffrt.h"
#include <native_avdemuxer.h>
#include <native_avsource.h>
#include <native_avformat.h>
#include "codec/video_decoder_engine.h"
#include "codec/video/decoder/video_demuxer.h"
#include "codec/common/codec_common.h"
#include "video_editor.h"

namespace OHOS {
namespace Media {

class VideoDecoder {
public:
    VideoDecoder(uint64_t id, const CodecOnInData& packetReadFunc, VideoDecodeCallback* decodeCallback);
    ~VideoDecoder();

public:
    VEFError Init(OH_AVFormat* videoFormat);
    VEFError SetNativeWindow(OHNativeWindow* surfaceWindow);
    VEFError Start();
    VEFError Stop();

private:
    VEFError CreateDecoder();
    VEFError ConfigureDecoder(OH_AVFormat* format);
    void CodecOnStreamChangedInner(OH_AVFormat* format);
    void CodecOnNeedInputDataInner(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data);
    void CodecOnNewOutputData(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data, OH_AVCodecBufferAttr* attr);

private:
    uint64_t id_ = 0;
    int fd_ = -1;
    std::string logTag_ = "";
    VideoDecodeCallback* cb_{ nullptr };
    OH_AVCodec* decoder_{ nullptr };
    std::string codecMime_;
    CodecOnInData packetReadFunc_{ nullptr };
    VideoDecodeCallback* decodeCallback_{ nullptr };
    CodecState state_{ CodecState::INIT };
    ffrt::task_handle taskHandle_{ nullptr };
};
} // namespace Media
} // namespace OHOS

#endif // OH_VEF_VIDEO_DECODER_H
