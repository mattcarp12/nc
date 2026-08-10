// TODO:
// Optimize by using O(1) space (i.e. only one extra array for output) -
// Write prefix products directly into result, then multiply backwards
// using a single integer accumulator

#include <cstddef>
#include <vector>
class Solution {
public:
    auto productExceptSelf(std::vector<int>& nums) -> std::vector<int>
    {
        // Step 1: create prefix products
        auto prefixProducts = std::vector<int>();
        prefixProducts.reserve(nums.size());
        prefixProducts.push_back(1);
        for (size_t i = 0; i < nums.size() - 1; i++) {
            prefixProducts.push_back(nums[i] * prefixProducts.back());
        }

        // Step 2: create suffix products
        auto suffixProducts = std::vector<int>();
        suffixProducts.reserve(nums.size());
        suffixProducts.push_back(1);
        for (size_t i = nums.size() - 1; i > 0; i--) {
            suffixProducts.push_back(nums[i] * suffixProducts.back());
        }

        // Step 3: multiply prefix and suffix products
        auto result = std::vector<int>();
        result.reserve(nums.size());
        for (size_t i = 0; i < nums.size(); i++) {
            result.push_back(prefixProducts[i] * suffixProducts[nums.size() - i - 1]);
        }

        return result;
    }
};

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Longest Consecutive Sequence")
{
    Solution sol;
    SUBCASE("Test Case 1")
    {
        // Prefix: [1, 1, 2, 8]
        // Suffix: [1, 6, 24, 48]
        std::vector<int> nums = { 1, 2, 4, 6 };
        std::vector<int> expected = { 48, 24, 12, 8 };
        CHECK(sol.productExceptSelf(nums) == expected);
    }

    SUBCASE("Test Case 2")
    {
        std::vector<int> nums = { -1, 0, 1, 2, 3 };
        std::vector<int> expected = { 0, -6, 0, 0, 0 };
        CHECK(sol.productExceptSelf(nums) == expected);
    }
}

#endif