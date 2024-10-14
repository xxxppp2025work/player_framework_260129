/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_AUDIO_ENCODER_H
#define OH_VEF_AUDIO_ENCODER_H

#include <mutex>
#include <string>
#include <native_avcodec_base.h>
#include <native_avmuxer.h>
#include "codec/common/codec_common.h"
#include "codec/common/codec_encoder.h"
#include "video_editor.h"

namespace OHOS {
namespace Media {

class AudioEncoder : public CodecEncoder {
public:
    AudioEncoder(uint64_t id, const CodecOnInData& pcmReadFunc, const CodecOnOutData& encodeCallback);
    ~AudioEncoder();

    VEFError Init(OH_AVFormat* format) override;
    VEFError Start() override;
    VEFError Stop() override;
    VEFError Finish() override;

private:
    VEFError CreateEncoder();
    VEFError ConfigureEncoder(OH_AVFormat* format);

    void CodecOnErrorInner(OH_AVCodec* codec, int32_t errorCode) override;
    void CodecOnStreamChangedInner(OH_AVFormat* format) override;
    void CodecOnNeedInputDataInner(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data) override;
    void CodecOnNewOutputDataInner(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data,
        OH_AVCodecBufferAttr* attr) override;

    CodecOnInData pcmReadFunc_;
    CodecOnOutData encodeCallback_;
    std::recursive_mutex encoderMutex_;
};
} // namespace Media
} // namespace OHOS

#endif // OH_VEF_AUDIO_ENCODER_H
