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

#include "math_utils.h"

namespace OHOS {
namespace Media {
static Mat3x3 BasisToPoints(Vec2 a, Vec2 b, Vec2 c, Vec2 d)
{
    Mat3x3 m = Mat3x3(Vec3(a, 1.0f), Vec3(b, 1.0f), Vec3(c, 1.0f));
    Vec3 v(d, 1.0f);
    v = MathUtils::Inversed(m) * v;
    Mat3x3 n = Mat3x3(v.x, 0.0, 0.0, 0.0, v.y, 0.0, 0.0, 0.0, v.z);
    return m * n;
}

Mat3x3 MathUtils::CalProj2DInv(const Mat4x4& mvp)
{
    float x = 1.0, y = 1.0;
    Vec4 a(-x, -y, 0.0, 1.0), b(x, -y, 0.0, 1.0), c(-x, y, 0.0, 1.0), d(x, y, 0.0, 1.0);
    a = mvp * a;
    b = mvp * b;
    c = mvp * c;
    d = mvp * d;
    return MathUtils::Inversed(BasisToPoints(Vec2(0.0, 0.0), Vec2(1.0, 0.0), Vec2(1.0, 1.0), Vec2(0.0, 1.0)) *
        MathUtils::Inversed(BasisToPoints((Vec2(a.x, a.y) / a.w + 1.0f) / 2.0f, (Vec2(b.x, b.y) / b.w + 1.0f) / 2.0f,
        (Vec2(d.x, d.y) / d.w + 1.0f) / 2.0f, (Vec2(c.x, c.y) / c.w + 1.0f) / 2.0f)));
}

double MathUtils::GetTriangleArea(const Vec2& p0, const Vec2& p1, const Vec2& p2)
{
    return std::abs((p2.x - p1.x) * (p0.y - p1.y) - (p2.y - p1.y) * (p0.x - p1.x));
}
}
}