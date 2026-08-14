

#include <cstdint>

uint32_t reverseBits(uint32_t n)
{
    uint32_t result { 0 };

    for (int i = 0; i < 32; i++) {
        // Get the ith bit by right shifting (>>) to the 0th position,
        // then & 1 checks if the last bit is zero or one and zeros
        // out all other bits.
        uint32_t bit = (n >> i) & 1;

        
        if (bit)
            result |= (1 << (31 - i));
    }
    return result;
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