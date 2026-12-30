#pragma once

#include <cmath>

#include "ember/core/math/mat4.h"
#include "ember/core/math/vec3.h"

namespace ember {
constexpr Mat4 translation(const Vec3& t) {
    Mat4 result = Mat4::identity();
    result(0, 3) = t.x;
    result(1, 3) = t.y;
    result(2, 3) = t.z;
    return result;
}
constexpr Mat4 scaling(const Vec3& s) {
    Mat4 result = Mat4::identity();
    result(0, 0) = s.x;
    result(1, 1) = s.y;
    result(2, 2) = s.z;
    return result;
}
inline Mat4 rotationZ(float radians) {
    const float c = std::cos(radians);
    const float s = std::sin(radians);
    Mat4 result = Mat4::identity();
    result(0, 0) = c;
    result(0, 1) = -s;
    result(1, 0) = s;
    result(1, 1) = c;
    return result;
}

}  // namespace ember
