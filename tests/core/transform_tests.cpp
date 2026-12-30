#include "ember/core/math/transform.h"

#include <gtest/gtest.h>

namespace ember {
    TEST(Transform, TranslationMovesPoint) {
    EXPECT_EQ((translation({1, 2, 3}) * Vec4{1, 1, 1, 1}), (Vec4{2, 3, 4, 1}));
}
}
