#include <gtest/gtest.h>
#include "translator.h"

TEST(CalculatorTest, ExampleFromTask) {
    EXPECT_DOUBLE_EQ(evaluate("1.34+(2+4.56*(3-3))"), 3.34);
}

TEST(CalculatorTest, PriorityAndParentheses) {
    EXPECT_DOUBLE_EQ(evaluate("2 + 3 * 4"), 14.0);
    EXPECT_DOUBLE_EQ(evaluate("(2 + 3) * 4"), 20.0);
    EXPECT_DOUBLE_EQ(evaluate("((1 + 2) * (3 + 4)) / 7"), 3.0);
}

TEST(CalculatorTest, FloatingPointNumbers) {
    EXPECT_NEAR(evaluate("0.5 * 4.2 + 1.1"), 3.2, 1e-9);
    EXPECT_NEAR(evaluate("7.5 / 2.5"), 3.0, 1e-9);
}

TEST(CalculatorTest, ErrorsAndExceptions) {
    EXPECT_THROW(evaluate("10 / (5 - 5)"), std::runtime_error);
    EXPECT_THROW(evaluate("(2 + 3"), std::invalid_argument);
    EXPECT_THROW(evaluate("2 + 3)"), std::invalid_argument);
    EXPECT_THROW(evaluate("1.2.3 + 4"), std::invalid_argument);
    EXPECT_THROW(evaluate("2 + a"), std::invalid_argument);
    EXPECT_THROW(evaluate(""), std::invalid_argument);
}
