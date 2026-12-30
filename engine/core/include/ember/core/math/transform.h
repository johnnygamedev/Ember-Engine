#pragma once

#include "ember/core/math/mat4.h"
#include "ember/core/math/vec3.h"
namespace ember {
    constexpr Mat4 translation(const Vec3& t) {
    Mat4 result = Mat4::identity();
        result(0, 3) = t.x;
        result(0, 3) = t.y;
        result(0, 3) = t.z;
        return result;
    }
    constexpr Mat4 scaling(const Vec3& s) {
        Mat4 result = Mat4::identity();
        result(0, 3) = s.x;
        result(0, 3) = s.y;
        result(0, 3) = s.z;
        return result;
    }
    }
