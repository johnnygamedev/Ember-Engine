#include <gtest/gtest.h>

#include "ember/core/math/vec3.h"

using ember::Vec3;

TEST(Vec3, AddAndSubtract) {
    const Vec3 a{1.0f, 2.0f, 3.0f};
    const Vec3 b{4.0f, 5.0f, 6.0f};
    EXPECT_EQ(a + b, (Vec3{5.0f, 7.0f, 9.0f}));
    EXPECT_EQ(b - a, (Vec3{3.0f, 3.0f, 3.0f}));
    EXPECT_EQ(-a, (Vec3{-1.0f, -2.0f, -3.0f}));
}

TEST(Vec3, ScalarMultiply) {
    EXPECT_EQ((Vec3{1.0f, -2.0f, 3.0f}) * 2.0f, (Vec3{2.0f, -4.0f, 6.0f}));
    EXPECT_EQ((0.5f * Vec3{2.0f, 4.0f, 8.0f}), (Vec3{1.0f, 2.0f, 4.0f}));
}

TEST(Vec3, DotProduct) {
    EXPECT_FLOAT_EQ(ember::dot({1.0f, 2.0f, 3.0f}, {4.0f, -5.0f, 6.0f}), 12.0f);
    EXPECT_FLOAT_EQ(ember::dot({1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}), 0.0f);
}

TEST(Vec3, CrossProductIsRightHanded) {
    const Vec3 x{1.0f, 0.0f, 0.0f};
    const Vec3 y{0.0f, 1.0f, 0.0f};
    const Vec3 z{0.0f, 0.0f, 1.0f};
    EXPECT_EQ(ember::cross(x, y), z);
    EXPECT_EQ(ember::cross(y, z), x);
    EXPECT_EQ(ember::cross(y, x), -z);
}

TEST(Vec3, CrossProductIsPerpendicular) {
    const Vec3 a{1.0f, 2.0f, 3.0f};
    const Vec3 b{-2.0f, 0.5f, 4.0f};
    const Vec3 c = ember::cross(a, b);
    EXPECT_NEAR(ember::dot(c, a), 0.0f, 1e-5f);
    EXPECT_NEAR(ember::dot(c, b), 0.0f, 1e-5f);
}

TEST(Vec3, LengthAndNormalize) {
    EXPECT_FLOAT_EQ(ember::length({3.0f, 4.0f, 0.0f}), 5.0f);
    const Vec3 n = ember::normalize({0.0f, 10.0f, 0.0f});
    EXPECT_FLOAT_EQ(n.y, 1.0f);
    EXPECT_FLOAT_EQ(ember::length(ember::normalize({1.0f, 2.0f, 3.0f})), 1.0f);
}

TEST(Vec3, NormalizeZeroVectorIsSafe) {
    EXPECT_EQ(ember::normalize(Vec3{}), Vec3{});
}

static_assert(ember::dot(Vec3{1, 2, 3}, Vec3{1, 2, 3}) == 14.0f, "dot is usable at compile time");
