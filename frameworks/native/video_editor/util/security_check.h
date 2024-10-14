/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef OH_VEF_SECURITY_CHECK_H
#define OH_VEF_SECURITY_CHECK_H

#define INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p) \
        { \
            if ((p) == nullptr) { \
                MEDIA_LOGE("%{public}s is nullptr", #p); \
                return; \
            } \
        }

#define INVALID_POINT2_CHECK_WITHOUT_RETURNCODE(p1, p2) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p1) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p2)

#define INVALID_POINT3_CHECK_WITHOUT_RETURNCODE(p1, p2, p3) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p1) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p2) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p3)

#define INVALID_POINT4_CHECK_WITHOUT_RETURNCODE(p1, p2, p3, p4) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p1) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p2) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p3) \
        INVALID_POINT_CHECK_WITHOUT_RETURNCODE(p4)

#define INVALID_POINT_CHECK_WITH_RETURNCODE(p, retcode) \
        { \
            if ((p) == nullptr) { \
                MEDIA_LOGE("%{public}s is nullptr", #p); \
                return retcode; \
            } \
        }

#define INVALID_POINT2_CHECK_WITH_RETURNCODE(p1, p2, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p1, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p2, retcode)

#define INVALID_POINT3_CHECK_WITH_RETURNCODE(p1, p2, p3, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p1, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p2, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p3, retcode)

#define INVALID_POINT4_CHECK_WITH_RETURNCODE(p1, p2, p3, p4, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p1, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p2, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p3, retcode) \
        INVALID_POINT_CHECK_WITH_RETURNCODE(p4, retcode)

#endif //OH_VEF_SECURITY_CHECK_H
