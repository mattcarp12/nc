#include <vector>
using namespace std;

/*
    Given an array nums containing n integers in the range [0, n]
    without any duplicates, return the single number in the range
    that is missing from nums.

    Follow-up: Could you implement a solution using only O(1) extra space
    complexity and O(n) runtime complexity?

*/

int missingNumber(vector<int>& nums)
{
    // Key observation: A xor A = 0, and A xor 0 = A,
    // so if we xor all the nums and also [0..n] we will
    // end with the single number that was missing from nums
    int res = nums.size();
    for (size_t i = 0; i < nums.size(); i++) {
        res = res ^ i ^ nums[i];
    }
    return res;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Valid Anagrams")
{
    SUBCASE("Test Case 1")
    {
        int missing = 2;
        vector<int> nums = { 3, 0, 1 };
        CHECK(missingNumber(nums) == missing);
    }

    SUBCASE("Test Case 2")
    {
        int missing = 1;
        vector<int> nums = { 2, 0 };
        CHECK(missingNumber(nums) == missing);
    }
}

#endif