
#include <unordered_set>
#include <vector>

bool hasDuplicate(std::vector<int>& nums)
{
    auto numsSet = std::unordered_set<int>();
    numsSet.reserve(nums.size());
    for (int num : nums) {
        auto it = numsSet.insert(num);
        if (!it.second) {
            return true;
        }
    }
    return false;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Contains Duplicates")
{
    SUBCASE("Test Case 1")
    {
        bool expected = true;
        std::vector<int> input = { 1, 2, 3, 3 };
        CHECK(hasDuplicate(input) == expected);
    }

    SUBCASE("Test Case 2")
    {
        bool expected = false;
        std::vector<int> input = { 1, 2, 3, 4 };
        CHECK(hasDuplicate(input) == expected);
    }

    SUBCASE("Test Case 3")
    {
        bool expected = false;
        std::vector<int> input = {};
        CHECK(hasDuplicate(input) == expected);
    }

    SUBCASE("Test Case 4")
    {
        bool expected = false;
        std::vector<int> input = { 1 };
        CHECK(hasDuplicate(input) == expected);
    }
}

#endif