#include <unordered_map>
#include <vector>

std::vector<int> twoSum(std::vector<int>& nums, int target)
{
    auto numsMap = std::unordered_map<int, int>();
    for (int i = 0; i < nums.size(); ++i) {
        int comp = target - nums[i];
        auto it = numsMap.find(comp);
        if (it != numsMap.end()) {
            return { it->second, i };
        }
        numsMap.insert({nums[i], i});
    }
    return {};
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Valid Anagrams")
{
    SUBCASE("Test Case 1")
    {
        std::vector<int> expected = { 0, 1 };
        std::vector<int> s = { 3, 4, 5, 6 };
        auto t = 7;
        CHECK(twoSum(s, t) == expected);
    }

    SUBCASE("Test Case 2")
    {
        std::vector<int> expected = { 0, 2 };
        std::vector<int> s = { 4, 5, 6 };
        auto t = 10;
        CHECK(twoSum(s, t) == expected);
    }

    SUBCASE("Test Case 3")
    {
        std::vector<int> expected = { 0, 1 };
        std::vector<int> s = { 5, 5 };
        auto t = 10;
        CHECK(twoSum(s, t) == expected);
    }
}

#endif