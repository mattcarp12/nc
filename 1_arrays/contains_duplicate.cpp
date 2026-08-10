#include <unordered_set>
#include <vector>

bool hasDuplicate(std::vector<int>& nums)
{
    std::unordered_set<int> seen;
    for (int num : nums) {
        if (seen.contains(num)) {
            return true;
        }
        seen.insert(num);
    }
    return false;
}