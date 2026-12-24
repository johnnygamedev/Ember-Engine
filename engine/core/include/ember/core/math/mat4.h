#pragma once
#include <array>
#include <cstddef>
#include "ember/core/math/vec4.h"
namespace ember {

struct Mat4 {
    std::array<float, 16> m{};

    constexpr float& operator()(int row, int col) {
        return m[static_cast<std::size_t>(col * 4 + row)];

   }

    constexpr float operator()(int row, int col) const { return m[static_cast<std::size_t>(col * 4 + row)];
    }


};
}  // namespace ember
