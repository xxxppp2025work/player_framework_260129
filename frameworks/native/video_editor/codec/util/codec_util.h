/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_CODEC_UTIL_H
#define OH_VEF_CODEC_UTIL_H

#include <native_averrors.h>

namespace OHOS {
namespace Media {
class CodecUtil {
public:
    static const char* GetCodecErrorStr(OH_AVErrCode errorCode);
};
} // namespace Media
} // namespace OHOS

#endif // OH_VEF_CODEC_UTIL_H