/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_VIDEO_ENCODER_H
#define OH_VEF_VIDEO_ENCODER_H

#include <mutex>
#include <string>
#include <functional>
#include <native_avcodec_base.h>
#include <native_avmuxer.h>
#include "video_editor.h"

namespace OHOS {
namespace Media {
using OnNewOutputDataCallBack = std::function<void(OH_AVMemory* data, OH_AVCodecBufferAttr* attr)>;

class VideoEncoder {
public:
    VideoEncoder(uint64_t id, const OnNewOutputDataCallBack& cb);
    ~VideoEncoder();

    VEFError Init(OH_AVFormat* format);
    VEFError Start();
    VEFError Stop();
    VEFError Finish();
    VEFError SendEOF();
    OHNativeWindow* GetOHNativeWindow();

    static void CodecOnStreamChanged(OH_AVCodec* codec, OH_AVFormat* format, void* userData);
    static void CodecOnNeedInputData(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data, void* userData);
    static void CodecOnError(OH_AVCodec* codec, int32_t errorCode, void* userData);
    static void CodecOnNewOutputData(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data, OH_AVCodecBufferAttr* attr,
        void* userData);

private:
    VEFError CreateEncoder(OH_AVFormat* format);
    VEFError ConfigureEncoder(OH_AVFormat* format);
    VEFError WriteFrame(OH_AVMemory* data, OH_AVCodecBufferAttr* attr);

private:
    std::string logTag_ = "";
    std::recursive_mutex encoderMutex_;
    OH_AVCodec* encoder_ = nullptr;
    std::atomic_bool running_ = false;
    OHNativeWindow* nativeWindow_ = nullptr;
    OnNewOutputDataCallBack onNewOutputDataCallBack_ = nullptr;
};
} // namespace Media
} // namespace OHOS

#endif // OH_VEF_VIDEO_ENCODER_H
