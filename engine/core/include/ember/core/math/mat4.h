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
    friend constexpr bool operator==(const Mat4&, const Mat4&) =default;
};
}  // namespace ember
