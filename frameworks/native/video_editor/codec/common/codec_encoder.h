/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_CODEC_ENCODER_H
#define OH_VEF_CODEC_ENCODER_H

#include <string>
#include "codec/common/codec_common.h"

namespace OHOS {
namespace Media {

class CodecEncoder {
public:
    CodecEncoder() = delete;
    CodecEncoder(uint64_t id, std::string logTag);
    virtual ~CodecEncoder();

    virtual VEFError Init(OH_AVFormat* format) = 0;
    virtual VEFError Start() = 0;
    virtual VEFError Stop() = 0;
    virtual VEFError Finish() = 0;

protected:
    OH_AVCodecAsyncCallback GetAVCodecAsyncCallback();

    uint64_t id_ { 0 };
    std::string logTag_;
    OH_AVCodec* encoder_ { nullptr };
    std::string codecMime_;
    CodecState state_;

private:
    virtual void CodecOnErrorInner(OH_AVCodec* codec, int32_t errorCode) = 0;
    virtual void CodecOnStreamChangedInner(OH_AVFormat* format) = 0;
    virtual void CodecOnNeedInputDataInner(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data) = 0;
    virtual void CodecOnNewOutputDataInner(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data,
        OH_AVCodecBufferAttr* attr) = 0;
};
} // namespace Media
} // namespace OHOS

#endif // OH_VEF_CODEC_ENCODER_H