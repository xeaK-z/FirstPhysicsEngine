#include <iostream>
#include <gtest/gtest.h>
#include "../includes/Vector2.hpp"

TEST(Vector2Tests, DefaultConstructorIsZeroVector){
    Vector2 v2;

    EXPECT_DOUBLE_EQ(v2.x, 0);
    EXPECT_DOUBLE_EQ(v2.y, 0);    
}

TEST(Vector2Tests, AddingVectors){
    Vector2 v1(1,0);
    Vector2 v2(5,3);

    Vector2 v3 = v1 + v2;

    EXPECT_EQ(Vector2(6, 3), v3);
}

TEST(Vector2Tests, IncorrectResultOfAddingVectors){
    Vector2 v1(1,0);
    Vector2 v2(5,3);

    Vector2 v3 = v1 + v2;

    EXPECT_NE(Vector2(), v3);
}


