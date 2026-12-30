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
inline Mat4 rotationX(float radians) {
    const float c = std::cos(radians);
    const float s = std::sin(radians);
    Mat4 result = Mat4::identity();
    result(1, 1) = c;
    result(1, 2) = -s;
    result(2, 1) = s;
    result(2, 2) = c;
    return result;
}
inline Mat4 rotationY(float radians) {
    const float c = std::cos(radians);
    const float s = std::sin(radians);
    Mat4 result = Mat4::identity();
    result(0, 0) = c;
    result(2, 0) = -s;
    result(0, 2) = s;
    result(2, 2) = c;
    return result;
}
inline Mat4 perspective(float fovY, float aspect, float zNear, float zFar) {
    const float f = 1.0f / std::tan(fovY / 2.0f);
    const float a = (zFar + zNear) / (zNear - zFar);
    const float b = 2.0f * zFar * zNear / (zNear - zFar);
    Mat4 result;
    result(0, 0) = f / aspect;
    result(1, 1) = f;
    result(2, 2) = a;
    result(2, 3) = b;
    result(3, 2) = -1.0f;
    return result;
}
inline Mat4 lookAt(const Vec3& eye, const Vec3& target, const Vec3& up) {
    const Vec3 forward = normalize(target - eye);
    const Vec3 right = normalize(cross(forward, up));
    const Vec3 camUp = cross(right, forward);
    Mat4 turn = Mat4::identity();
    turn(0, 0) = right.x;
    turn(0, 1) = right.y;
    turn(0, 2) = right.z;
    turn(1, 0) = camUp.x;
    turn(1, 1) = camUp.y;
    turn(1, 2) = camUp.z;
    turn(2, 0) = -forward.x;
    turn(2, 1) = -forward.y;
    turn(2, 2) = -forward.z;
    return turn * translation(-eye);
}

}  // namespace ember
