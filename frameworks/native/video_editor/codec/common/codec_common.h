/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_CODEC_COMMON_H
#define OH_VEF_CODEC_COMMON_H

#include <functional>
#include <native_avcodec_base.h>
#include "video_editor.h"

namespace OHOS {
namespace Media {

enum class CodecResult : uint32_t { SUCCESS = 0, FAILED, CANCELED };
enum class CodecState : uint32_t { INIT = 0, RUNNING, FINISH_SUCCESS, FINISH_FAILED, CANCEL };

using CodecOnInData = std::function<VEFError(OH_AVCodec* codec, OH_AVMemory* data, OH_AVCodecBufferAttr* attr)>;
using CodecOnOutData = std::function<VEFError(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data,
    OH_AVCodecBufferAttr* attr)>;

struct PcmData {
    std::vector<uint8_t> data;
    int64_t pts;
    uint32_t flags;
};
} // namespace Media
} // namespace OHOS

#endif // OH_VEF_CODEC_COMMON_H