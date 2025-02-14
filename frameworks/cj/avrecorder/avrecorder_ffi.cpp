/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "avrecorder_ffi.h"
#include "cj_avrecorder.h"
#include "media_log.h"
#include "media_core.h"

namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_RECORDER, "AVRecorderFfi"};
}

namespace OHOS {
namespace Media {
using namespace OHOS::FFI;

extern "C" {
int64_t FfiOHOSMediaAVRecorderCreateAVRecorder(int32_t *errCode)
{
    return CjAVRecorder().CreateAVRecorder(errCode);
}

int32_t FfiOHOSMediaAVRecorderPrepare(int64_t id, CAVRecorderConfig config)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI Prepare - cjAVRecorder is nullptr!");
        return -1;
    }
    return cjAVRecorder->Prepare(config);
}

char* FfiOHOSMediaAVRecorderGetInputSurface(int64_t id, int32_t *errCode)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI GetInputSurface - cjAVRecorder is nullptr!");
        return nullptr;
    }
    return cjAVRecorder->GetInputSurface(errCode);
}

int32_t FfiOHOSMediaAVRecorderStart(int64_t id)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI start - cjAVRecorder is nullptr!");
        return -1;
    }
    return cjAVRecorder->Start();
}

int32_t FfiOHOSMediaAVRecorderPause(int64_t id)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI pause - cjAVRecorder is nullptr!");
        return -1;
    }
    return cjAVRecorder->Pause();
}

int32_t FfiOHOSMediaAVRecorderResume(int64_t id)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI Resume - cjAVRecorder is nullptr!");
        return -1;
    }
    return cjAVRecorder->Resume();
}

int32_t FfiOHOSMediaAVRecorderStop(int64_t id)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI Stop - cjAVRecorder is nullptr!");
        return -1;
    }
    return cjAVRecorder->Stop();
}

int32_t FfiOHOSMediaAVRecorderReset(int64_t id)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI Reset - cjAVRecorder is nullptr!");
        return -1;
    }
    return cjAVRecorder->Reset();
}

int32_t FfiOHOSMediaAVRecorderRelease(int64_t id)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI Release - cjAVRecorder is nullptr!");
        return -1;
    }
    return cjAVRecorder->Release();
}

CAVRecorderConfig FfiOHOSMediaAVRecorderGetAVRecorderConfig(int64_t id, int32_t *errCode)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI GetAVRecorderConfig - cjAVRecorder is nullptr!");
        *errCode = -1;
        CAVRecorderConfig retConfig = {};
        return retConfig;
    }
    return cjAVRecorder->GetAVRecorderConfig(errCode);
}

int32_t FfiOHOSMediaAVRecorderGetAudioCapturerMaxAmplitude(int64_t id, int32_t *errCode)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI GetAudioCapturerMaxAmplitude - cjAVRecorder is nullptr!");
        return -1;
    }
    return cjAVRecorder->GetAudioCapturerMaxAmplitude(errCode);
}

void FfiOHOSMediaAVRecorderUpdateRotation(int64_t id, int32_t rotation, int32_t *errCode)
{
    auto cjAVRecorder = FFIData::GetData<CjAVRecorder>(id);
    if (!cjAVRecorder) {
        MEDIA_LOGE("FFI UpdateRotation - cjAVRecorder is nullptr!");
        return;
    }
    cjAVRecorder->UpdateRotation(rotation, errCode);
}
}
}
}