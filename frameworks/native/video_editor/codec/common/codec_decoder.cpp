/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "codec/common/codec_decoder.h"
#include "codec/util/codec_util.h"
#include "media_log.h"

namespace OHOS {
namespace Media {
namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_VIDEOEDITOR, "VideoEditorDecode"};
}

CodecDecoder::CodecDecoder(uint64_t id, std::string logTag)
    : id_(id), logTag_(logTag + " " + std::to_string(id))
{
}

CodecDecoder::~CodecDecoder()
{
}

OH_AVCodecAsyncCallback CodecDecoder::GetAVCodecAsyncCallback()
{
    auto CodecOnErrorImpl = [](OH_AVCodec* codec, int32_t errorCode, void* context) {
        auto error = static_cast<OH_AVErrCode>(errorCode);
        CodecDecoder* decoder = static_cast<CodecDecoder*>(context);
        if (decoder == nullptr) {
            MEDIA_LOGE("decoder CodecOnError, context is nullptr, error: %{public}d(%{public}s).", error,
                CodecUtil::GetCodecErrorStr(error));
            return;
        }
        decoder->CodecOnErrorInner(codec, errorCode);
    };
    auto CodecOnStreamChangedImpl = [](OH_AVCodec* codec, OH_AVFormat* format, void* context) {
        CodecDecoder* decoder = static_cast<CodecDecoder*>(context);
        if (decoder == nullptr) {
            MEDIA_LOGE("decoder CodecOnStreamChanged, context is nullptr.");
            return;
        }
        decoder->CodecOnStreamChangedInner(format);
    };
    auto CodecOnNeedInputDataImpl = [](OH_AVCodec* codec, uint32_t index, OH_AVMemory* data, void* context) {
        CodecDecoder* decoder = static_cast<CodecDecoder*>(context);
        if (decoder == nullptr) {
            MEDIA_LOGE("decoder CodecOnNeedInputData, context is nullptr.");
            return;
        }
        decoder->CodecOnNeedInputDataInner(codec, index, data);
    };
    auto CodecOnNewOutputDataImpl = [](OH_AVCodec* codec, uint32_t index, OH_AVMemory* data, OH_AVCodecBufferAttr* attr,
        void* context) {
        CodecDecoder* decoder = static_cast<CodecDecoder*>(context);
        if (decoder == nullptr) {
            MEDIA_LOGE("decoder CodecOnNewOutputData, context is nullptr.");
            return;
        }
        decoder->CodecOnNewOutputDataInner(codec, index, data, attr);
    };
    // 设置回调
    return { CodecOnErrorImpl, CodecOnStreamChangedImpl, CodecOnNeedInputDataImpl, CodecOnNewOutputDataImpl };
}
} // namespace Media
} // namespace OHOS