

#include <cstdint>

uint32_t reverseBits(uint32_t n)
{
    // uint32_t res { 0 };
    // for (int i = 0; i < 32; i++) {
    //     res = (res << 1) | (n & 1);
    //     n >>= 1;
    // }
    // return res;
    return __builtin_bitreverse32(n);
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Valid Anagrams")
{
    SUBCASE("Test Case 1")
    {
        uint32_t expected = 2818572288;
        uint32_t n = 21;
        CHECK(reverseBits(n) == expected);
    }
}

#endif