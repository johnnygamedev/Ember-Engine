#include <gtest/gtest.h>
#include "ember/core/math/mat4.h"
using ember::Mat4;

TEST(Mat4, ColumnMajorLayout) {
    Mat4 t = Mat4::identity();
    t(0, 3) = 5.0f;
    EXPECT_EQ(t.m[12], 5.0f);
    EXPECT_EQ(t(1, 1), 1.0f);
    EXPECT_EQ(t(1, 0), 0.0f);
}
