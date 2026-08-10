#include <unordered_set>
#include <vector>

auto longestConsecutive(std::vector<int>& nums) -> int
{
    auto numSet = std::unordered_set<int>();
    // Step 1: Put all numbers in hash map
    for (int num : nums) {
        numSet.insert(num);
    }

    // Step 2: Identify all starts of a sequence
    auto starts = std::vector<int>();
    for (int num : nums) {
        if (!numSet.contains(num - 1)) {
            starts.push_back(num);
        }
    }

    // Step 3: Iterate through all starts, and see how
    // long the sequence will go
    int longestSeq = 0;
    for (int start : starts) {
        int currSeq = 0;
        while (numSet.contains(start)) {
            currSeq++;
            start++;
        }
        if (currSeq > longestSeq)
            longestSeq = currSeq;
    }

    return longestSeq;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Longest Consecutive Sequence")
{
    SUBCASE("Test Case 1")
    {
        std::vector<int> nums = { 2, 20, 4, 10, 3, 4, 5 };
        int expected = 4;
        CHECK(longestConsecutive(nums) == expected);
    }

    SUBCASE("Test Case 2")
    {
        std::vector<int> nums = { 0, 3, 2, 5, 4, 6, 1, 1 };
        int expected = 7;
        CHECK(longestConsecutive(nums) == expected);
    }
}

#endif