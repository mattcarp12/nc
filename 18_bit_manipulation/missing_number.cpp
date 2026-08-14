#include <vector>
using namespace std;

/*
    A xor A = 0
    A xor 0 = A

    We want to XOR all the numbers in two lists:
    [0..n] (size n+1), and
    nums (size n)

*/

int missingNumber(vector<int>& nums)
{
    int missingNum = nums.size();
    for (int i = 0; i < nums.size(); i++) {
        missingNum ^= i ^ nums[i];
    }
    return missingNum;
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