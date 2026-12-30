#include "ember/core/math/transform.h"

#include <gtest/gtest.h>
#include <numbers>

namespace ember {
TEST(Transform, TranslationMovesPoint) {
    EXPECT_EQ((translation({1, 2, 3}) * Vec4{1, 1, 1, 1}), (Vec4{2, 3, 4, 1}));
}
TEST(Transform, ScalingStretchesEachAxis) {
    EXPECT_EQ((scaling({2, 3, 4}) * Vec4{1, 1, 1, 1}), (Vec4{2, 3, 4, 1}));
}

TEST(Transform, OrderMatters) {
    const Mat4 t = translation({5, 0, 0});
    const Mat4 s = scaling({2, 2, 2});
    const Vec4 p{1, 0, 0, 1};
    EXPECT_EQ((t * s * p), (Vec4{7, 0, 0, 1}));
    EXPECT_EQ((s * t * p), (Vec4{12, 0, 0, 1}));
}
TEST(Transform, RotationZTurnsXIntoY) {
    const Vec4 v = rotationZ(std::numbers::pi_v<float> / 2.0f) * Vec4{1, 0, 0, 1};
    EXPECT_NEAR(v.x, 0.0f, 1e-6f);
    EXPECT_NEAR(v.y, 1.0f, 1e-6f);
}

TEST(Transform, RotationZTurnsYIntoMinusX) {
    const Vec4 v = rotationZ(std::numbers::pi_v<float> / 2.0f) * Vec4{0, 1, 0, 1};
    EXPECT_NEAR(v.x, -1.0f, 1e-6f);
    EXPECT_NEAR(v.y, 0.0f, 1e-6f);
}
TEST(Transform, RotationXTurnsYIntoZ) {
    const Mat4 r = rotationX(std::numbers::pi_v<float> / 2.0f);
    const Vec4 y = r * Vec4{0, 1, 0, 1};
    EXPECT_NEAR(y.y, 0.0f, 1e-6f);
    EXPECT_NEAR(y.z, 1.0f, 1e-6f);

    const Vec4 z = r * Vec4{0, 0, 1, 1};
    EXPECT_NEAR(z.y, -1.0f, 1e-6f);
    EXPECT_NEAR(z.z, 0.0f, 1e-6f);
}
TEST(Transform, RotationYTurnsZIntoX) {
    const Mat4 r = rotationY(std::numbers::pi_v<float> / 2.0f);
    const Vec4 z = r * Vec4{0, 0, 1, 1};
    EXPECT_NEAR(z.x, 1.0f, 1e-6f);
    EXPECT_NEAR(z.z, 0.0f, 1e-6f);

    const Vec4 x = r * Vec4{1, 0, 0, 1};
    EXPECT_NEAR(x.x, 0.0f, 1e-6f);
    EXPECT_NEAR(x.z, -1.0f, 1e-6f);
}
}  // namespace ember
