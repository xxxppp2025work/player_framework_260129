/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "codec/util/codec_util.h"

namespace OHOS {
namespace Media {

const char* CodecUtil::GetCodecErrorStr(OH_AVErrCode errorCode)
{
    switch (errorCode) {
        case AV_ERR_OK:
            return "AV_ERR_OK";
        case AV_ERR_NO_MEMORY:
            return "AV_ERR_NO_MEMORY";
        case AV_ERR_OPERATE_NOT_PERMIT:
            return "AV_ERR_OPERATE_NOT_PERMIT";
        case AV_ERR_INVALID_VAL:
            return "AV_ERR_INVALID_VAL";
        case AV_ERR_IO:
            return "AV_ERR_IO";
        case AV_ERR_TIMEOUT:
            return "AV_ERR_TIMEOUT";
        case AV_ERR_UNKNOWN:
            return "AV_ERR_UNKNOWN";
        case AV_ERR_SERVICE_DIED:
            return "AV_ERR_SERVICE_DIED";
        case AV_ERR_INVALID_STATE:
            return "AV_ERR_INVALID_STATE";
        case AV_ERR_UNSUPPORT:
            return "AV_ERR_UNSUPPORT";
        default:
            break;
    }
    return "?";
}
} // namespace Media
} // namespace OHOS
