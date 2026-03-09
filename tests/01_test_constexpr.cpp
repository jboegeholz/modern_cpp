
#include <gtest/gtest.h>
#include <numbers>

#define THE_ANSWER 42
constexpr int ANSWER = 42;


constexpr int square(int x) {
    return x * x;
}


static_assert(square(4) == 16);

TEST(ConstexprTest, Squared) {
    int x = 7;
    int squared = square(x);
    EXPECT_EQ(squared, 49);
}


consteval int factorial(int n) {
    return (n <= 1) ? 1 : (n * factorial(n - 1));
}

static_assert(factorial(5) == 120);

/*TEST(ConstexprTest, Factorial) {
    int a = 7;
    int b = factorial(a);
    EXPECT_EQ(b, 49);
}*/

constinit std::atomic<int> counter{0};
constexpr std::atomic<int> counter_2{0};
