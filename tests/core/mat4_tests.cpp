#include <gtest/gtest.h>
#include "ember/core/math/mat4.h"
using ember::Mat4;
using ember::Vec4;

TEST(Mat4, ColumnMajorLayout) {
    Mat4 t = Mat4::identity();
    t(0, 3) = 5.0f;
    EXPECT_EQ(t.m[12], 5.0f);
    EXPECT_EQ(t(1, 1), 1.0f);
    EXPECT_EQ(t(1, 0), 0.0f);
}
static Mat4 fromRows(const float (&r)[4][4]) {
    Mat4 out;
    for (int row = 0; row < 4; ++row)
        for (int col = 0; col < 4; ++col) out(row, col) = r[row][col];
    return out;
}

TEST(Mat4, IdentityLeavesMatrixUnchanged) {
    const Mat4 a = fromRows({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}});
    EXPECT_EQ(Mat4::identity() * a, a);
    EXPECT_EQ(a * Mat4::identity(), a);
}

TEST(Mat4, MultiplyKnownResult) {
    const Mat4 a = fromRows({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}});
    const Mat4 b = fromRows({{2, 1, 0, 0}, {0, 2, 1, 0}, {0, 0, 2, 1}, {0, 0, 0, 2}});
    const Mat4 expected = fromRows({{2, 5, 8, 11}, {10, 17, 20, 23}, {18, 29, 32, 35}, {26, 41, 44, 47}});
    EXPECT_EQ(a * b, expected);
    EXPECT_NE(b * a, expected);
}

TEST(Mat4, TranslationMovesPointsNotDirections) {
    Mat4 t = Mat4::identity();
    t(0, 3) = 1.0f;
    t(1, 3) = 2.0f;
    t(2, 3) = 3.0f;
    EXPECT_EQ((t * Vec4{0, 0, 0, 1}), (Vec4{1, 2, 3, 1}));
    EXPECT_EQ((t * Vec4{1, 0, 0, 0}), (Vec4{1, 0, 0, 0}));
}
