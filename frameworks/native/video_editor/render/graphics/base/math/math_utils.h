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

#ifndef OH_VEF_GRAPHICS_RENDER_MATH_UTIL_H
#define OH_VEF_GRAPHICS_RENDER_MATH_UTIL_H

#include <vector>
#include "third_party/externals/oboe/samples/RhythmGame/third_party/glm/geometric.hpp"
#include "third_party/externals/oboe/samples/RhythmGame/third_party/glm/trigonometric.hpp"
#include "third_party/externals/oboe/samples/RhythmGame/third_party/glm/gtc/matrix_transform.hpp"
#include "third_party/externals/oboe/samples/RhythmGame/third_party/glm/gtx/matrix_transform_2d.hpp"
#include "third_party/externals/oboe/samples/RhythmGame/third_party/glm/gtc/type_ptr.hpp"
#include "render_matrix.h"
#include "render_vector.h"

namespace OHOS {
namespace Media {
class MathUtils {
public:
    template <class T> static T Radians(T degrees)
    {
        return glm::radians(degrees);
    }

    template <class T> static T Degrees(T radians)
    {
        return glm::degrees(radians);
    }

    template <class R, class TL, class TR> static void Multiply(R& result, const TL& left, const TR& right)
    {
        static_assert(std::is_same_v<R, decltype(std::declval<TL>() * std::declval<TR>())>,
            "MathUtils::Multiply(): Wrong R Type!");
        result = left * right;
    }

    template<class R, class T> static void Transpose(R& result, const T& in)
    {
        static_assert(std::is_same_v<R, decltype(glm::transpose(in))>, "MathUtils::Transpose(): Wrong R Type!");
        result = glm::transpose(in);
    }

    template<class R, class T> static R Transposed(const T& in)
    {
        static_assert(std::is_same_v<R, decltype(glm::transpose(in))>, "MathUtils::Transpose(): Wrong R Type!");
        return glm::transpose(in);
    }

    template <class T> static void Inverse(T& result, const T& in)
    {
        result = glm::inverse(in);
    }

    template <class T> static T Inversed(const T& in)
    {
        return glm::inverse(in);
    }

    template <class T> static float Determinant(const T& in)
    {
        return glm::determinant(in);
    }

    template <class T> static float Length(const T& in)
    {
        return glm::length(in);
    }

    template <class T> static void Normalize(T& result, const T& in)
    {
        result = glm::normalize(in);
    }

    template <class T> static void Normalize(const T& in)
    {
        return glm::normalize(in);
    }

    template <class T, class V> static void Translate(T& result, const T& src, const V& trans)
    {
        result = glm::translate(src, trans);
    }

    template <class T, class... Vs> static void Rotate(T& result, const T& src, float radians, const Vs&... v)
    {
        result = glm::rotate(src, radians, v...);
    }

    template <class T, class V> static void Scale(T& result, const T& src, const V& scale)
    {
        result = glm::scale(src, scale);
    }

    static Mat4x4 Perspective(float fov, float aspect, float nearV, float farV)
    {
        return glm::perspective(fov, aspect, nearV, farV);
    }

    static Mat3x3 CalProj2DInv(const Mat4x4& mvp);

    static double GetTriangleArea(const Vec2& p0, const Vec2& p1, const Vec2& p2);

    template <class T> static const void* NativePtr(const T& v)
    {
        return reinterpret_cast<const void*>(glm::value_ptr(v));
    }
};
}
}
#endif