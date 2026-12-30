#include "ember/core/math/transform.h"

#include <gtest/gtest.h>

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
    }
