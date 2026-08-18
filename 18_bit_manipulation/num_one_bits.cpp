#include <bit>
#include <cstdint>

int hammingWeight(uint32_t n)
{
    // int res { 0 };
    // for (int i = 0; i < 32; i++) {
    //     res += n & 1;
    //     n >>= 1;
    // }
    // return res;
    return std::popcount(n);
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Number of 1 Bits")
{
    SUBCASE("Test Case 1")
    {
        uint32_t n = 0b00000000000000000000000000010111;
        int expected = 4;
        CHECK(hammingWeight(n) == expected);
    }
    SUBCASE("Test Case 2")
    {
        uint32_t n = 0b01111111111111111111111111111101;
        int expected = 30;
        CHECK(hammingWeight(n) == expected);
    }
}

#endif