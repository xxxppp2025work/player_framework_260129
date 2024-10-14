/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_AUDIO_DECODER_H
#define OH_VEF_AUDIO_DECODER_H

#include "codec/common/codec_decoder.h"
#include <cstdint>

namespace OHOS {
namespace Media {

class AudioDecoder : public CodecDecoder {
public:
    AudioDecoder(uint64_t id, const CodecOnInData& packetReadFunc, const CodecOnOutData& decodeCallback);
    ~AudioDecoder();

public:
    VEFError Init(OH_AVFormat* format) override;
    VEFError Start() override;
    VEFError Stop() override;

private:
    VEFError CreateDecoder();
    VEFError ConfigureDecoder(OH_AVFormat* format);
    void CodecOnErrorInner(OH_AVCodec* codec, int32_t errorCode) override;
    void CodecOnStreamChangedInner(OH_AVFormat* format) override;
    void CodecOnNeedInputDataInner(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data) override;
    void CodecOnNewOutputDataInner(OH_AVCodec* codec, uint32_t index, OH_AVMemory* data,
        OH_AVCodecBufferAttr* attr) override;

    CodecOnInData packetReadFunc_;
    CodecOnOutData decodeCallback_;
};
} // namespace Media
} // namespace OHOS

#endif // OH_VEF_AUDIO_DECODER_H