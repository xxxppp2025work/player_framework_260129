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
#include "glm/geometric.hpp"
#include "glm/trigonometric.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/matrix_transform_2d.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "render_matrix.h"
#include "render_vector.h"

namespace OHOS {
namespace Media {
class MathUtils {
public:
    constexpr const static double PI = 3.14159265358979323846264338327f;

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

    static Mat4x4 Frustum(float left, float right, float bottom, float top, float nearV, float farV)
    {
        return glm::frustum(left, right, bottom, top, nearV, farV);
    }

    static Mat4x4 Perspective(float fov, float aspect, float nearV, float farV)
    {
        return glm::perspective(fov, aspect, nearV, farV);
    }

    static Mat4x4 Ortho(float left, float right, float bottom, float top, float nearV, float farV)
    {
        return glm::ortho(left, right, bottom, top, nearV, farV);
    }

    static Mat3x3 CalProj2D(const Vec2& sa, const Vec2& sb, const Vec2& sc, const Vec2& sd, const Vec2& da,
        const Vec2& db, const Vec2& dc, const Vec2& dd);

    static Mat3x3 CalProj2D(const Mat4x4& mvp);

    static Mat3x3 CalProj2DInv(const Mat4x4& mvp);
    // rect的顶点按逆时针顺序输入
    static bool isPointInRect(const Vec2& p, const Vec2& rectP0, const Vec2& rectP1, const Vec2& rectP2,
    const Vec2& rectP3);

    static bool IsSegmentsCross(const Vec2& s0, const Vec2& e0, const Vec2& s1, const Vec2& e1);

    static double GetTriangleArea(const Vec2& p0, const Vec2& p1, const Vec2& p2);
    // 如果两个线段共线且重合，会返回重合部分的两个端点
    static void GetSegmentsCrossPoints(const Vec2& s0, const Vec2& e0, const Vec2& s1, const Vec2& e1,
        std::vector<Vec2>& result);
    // 获取两个矩形相交区域的所有顶点，每个rect的顶点需要按逆时针顺序输入，结果中可能存在重复元素
    static std::vector<Vec2> GetTwoRectCrossAreaPoints(const Vec2& a0, const Vec2& a1, const Vec2& a2, const Vec2& a3,
        const Vec2& b0, const Vec2& b1, const Vec2& b2, const Vec2& b3);

    template <class T> static const void* NativePtr(const T& v)
    {
        return reinterpret_cast<const void*>(glm::value_ptr(v));
    }
};
}
}
#endif