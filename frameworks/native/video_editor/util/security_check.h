/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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

#ifndef OH_VEF_SECURITY_CHECK_H
#define OH_VEF_SECURITY_CHECK_H

namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_VIDEOEDITOR, "VESecurityCheck"};
}

static inline void INVALID_POINT_CHECK_WITHOUT_RETURNCODE(const void* p) \
{
    if ((p) == nullptr) {
        MEDIA_LOGE("pointer is nullptr");
        return;
    }
}

static inline void INVALID_POINT2_CHECK_WITHOUT_RETURNCODE(void* p1, void* p2)
{
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p1);
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p2);
}


static inline void INVALID_POINT3_CHECK_WITHOUT_RETURNCODE(void* p1, void* p2, void* p3)
{
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p1);
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p2);
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p3);
}

static inline void INVALID_POINT4_CHECK_WITHOUT_RETURNCODE(void* p1, void* p2, void* p3, void* p4)
{
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p1);
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p2);
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p3);
    INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p4);
}

static inline OHOS::Media::VEFError INVALID_POINT_CHECK_WITH_RETURNCODE(const void* p,
    const ::OHOS::Media::VEFError retcode)
{
    if ((p) == nullptr) {
        MEDIA_LOGE("pointer is nullptr");
    }
    return retcode;
}

static inline void INVALID_POINT2_CHECK_WITH_RETURNCODE(void* p1, void* p2, const ::OHOS::Media::VEFError retcode)
{
    INVALID_POINT_CHECK_WITH_RETURNCODE(p1, retcode);
    INVALID_POINT_CHECK_WITH_RETURNCODE(p2, retcode);
}

static inline void INVALID_POINT3_CHECK_WITH_RETURNCODE(void* p1, void* p2, void* p3,
    const ::OHOS::Media::VEFError retcode)
{
    INVALID_POINT_CHECK_WITH_RETURNCODE(p1, retcode);
    INVALID_POINT_CHECK_WITH_RETURNCODE(p2, retcode);
    INVALID_POINT_CHECK_WITH_RETURNCODE(p3, retcode);
}

static inline void INVALID_POINT4_CHECK_WITH_RETURNCODE(void* p1, void* p2, void* p3, void* p4,
    const ::OHOS::Media::VEFError retcode)
{
    INVALID_POINT_CHECK_WITH_RETURNCODE(p1, retcode);
    INVALID_POINT_CHECK_WITH_RETURNCODE(p2, retcode);
    INVALID_POINT_CHECK_WITH_RETURNCODE(p3, retcode);
    INVALID_POINT_CHECK_WITH_RETURNCODE(p4, retcode);
}

#endif //OH_VEF_SECURITY_CHECK_H
