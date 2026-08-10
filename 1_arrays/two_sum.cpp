#include <unordered_map>
#include <vector>

class Solution {
public:
    std::vector<int> twoSum(std::vector<int>& nums, int target)
    {
        std::unordered_map<int, int> map;
        map.reserve(nums.size());

        for (int i = 0; i < nums.size(); ++i) {
            int complement = target - nums[i];

            // Optimization 2: Check existence directly
            if (map.contains(complement)) {
                // Optimization 3: Return immediately with initializer list
                // No need for a 'res' vector variable
                return { map[complement], static_cast<int>(i) };
            }

            map[nums[i]] = i;
        }

        return {};
    }
};