
int climbStairs(int n) { 
    if (n <= 2) return n;
    int prev2 = 1; // ways to reach step 1
    int prev1 = 2; // ways to reach step 2

    for (int i = 3; i <= n; i++) {
        int current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }

    return prev1;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Number of 1 Bits")
{
    SUBCASE("Test Case 1")
    {
        int n = 2;
        int expected = 2;
        CHECK(climbStairs(n) == expected);
    }
    SUBCASE("Test Case 2")
    {
        int n = 3;
        int expected = 3;
        CHECK(climbStairs(n) == expected);
    }
    SUBCASE("Test Case 3")
    {
        int n = 10;
        int expected = 89;
        CHECK(climbStairs(n) == expected);
    }
}

#endif