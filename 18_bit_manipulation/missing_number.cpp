#include <vector>
using namespace std;

/*
    A xor A = 0
    A xor 0 = A

    We want to XOR all the numbers in two lists:
    [0..n] (size n+1), and
    nums (size n)

    Alternative: Sum the numbers and subtract from n*(n+1)/2.
    The problem is that this might cause integer overflow for
    large lists of large numbers.

    The bit manipulation solution computes the answer "in-place".
*/

int missingNumber(vector<int>& nums) {
    int target = nums.size();
    for (int i = 0; i < nums.size(); ++i) {
        target = target ^ nums[i] ^ i;
    }
    return target;
}


#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Valid Anagrams")
{
    SUBCASE("Test Case 1")
    {
        int missing = 2;
        vector<int> nums = {3,0,1};
        CHECK(missingNumber(nums) == missing);
    }

    SUBCASE("Test Case 2")
    {
        int missing = 1;
        vector<int> nums = {2,0};
        CHECK(missingNumber(nums) == missing);
    }

}

#endif