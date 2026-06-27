#include <iostream>
#include <gtest/gtest.h>
#include "../includes/Vector2.hpp"

TEST(Vector2Tests, DefaultConstructorIsZeroVector){
    Vector2 v2;

    EXPECT_DOUBLE_EQ(v2.x, 0);
    EXPECT_DOUBLE_EQ(v2.y, 0);    
}