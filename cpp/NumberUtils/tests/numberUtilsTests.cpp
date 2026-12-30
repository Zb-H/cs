#include <gtest/gtest.h>
#include "numberUtils.h"

TEST(NumberUtilsTests, IsEven){
    EXPECT_TRUE(isEven(10));
    EXPECT_FALSE(isEven(5));
}

TEST(NumberUtilsTests, Factorial){
    EXPECT_EQ(factorial(13), 6227020800LL);
    EXPECT_EQ(factorial(20), 2432902008176640000LL);
}
