#pragma once
#include <array>
#include <cstddef>
#include "ember/core/math/vec4.h"
namespace ember {

struct Mat4 {
    std::array<float, 16> m{};

    constexpr float& operator()(int row, int col) { return m[static_cast<std::size_t>(col * 4 + row)]; }

    constexpr float operator()(int row, int col) const { return m[static_cast<std::size_t>(col * 4 + row)]; }

    static constexpr Mat4 identity() {
        Mat4 result;
        for (int i = 0; i < 4; ++i) {
            result(i, i) = 1.0f;
        }
        return result;
    }
    friend constexpr bool operator==(const Mat4&, const Mat4&) = default;
};
constexpr Mat4 operator*(const Mat4& a, const Mat4& b) {
    Mat4 result;
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += a(row, k) * b(k, col);
            }
            result(row, col) = sum;
        }
    }
    return result;
}

constexpr Vec4 operator*(const Mat4& a, const Vec4& v) {
    return {a(0, 0) * v.x + a(0, 1) * v.y + a(0, 2) * v.z + a(0, 3) * v.w,
            a(1, 0) * v.x + a(1, 1) * v.y + a(1, 2) * v.z + a(1, 3) * v.w,
            a(2, 0) * v.x + a(2, 1) * v.y + a(2, 2) * v.z + a(2, 3) * v.w,
            a(3, 0) * v.x + a(3, 1) * v.y + a(3, 2) * v.z + a(3, 3) * v.w};
}
}  // namespace ember
