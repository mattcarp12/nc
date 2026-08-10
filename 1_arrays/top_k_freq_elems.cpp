#include <cstddef>
#include <iostream>
#include <ranges>
#include <unordered_map>
#include <vector>
using namespace std;

vector<int> topKFrequent(vector<int>& nums, int k)
{
    static const auto fast_io = []() {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);
        return 0;
    }();
    // Create a frequency map
    auto freqMap = unordered_map<int, int>();
    freqMap.reserve(nums.size());
    for (int num : nums) {
        freqMap[num]++;
    }

    auto buckets = vector<vector<int>>(nums.size() + 1);
    for (auto [k, v] : freqMap) {
        buckets[v].push_back(k);
    }

    auto res = vector<int>();
    res.reserve(k);
    for (auto& bucket : buckets | std::views::reverse) {
        for (int num : bucket) {
            res.push_back(num);
            if (res.size() == k)
                return res;
        }
    }
}

vector<int> topKFrequent2(vector<int>& nums, int k) {
        int n = nums.size();
        
        // 1. Build frequency map
        unordered_map<int, int> freqMap;
        freqMap.reserve(n);
        for (int num : nums) {
            freqMap[num]++;
        }

        int uniqueCount = freqMap.size();

        // 2. Count how many numbers share each frequency
        vector<int> freqCounts(n + 1, 0);
        for (const auto& [num, freq] : freqMap) {
            freqCounts[freq]++;
        }

        // 3. Compute prefix sums (offsets) to determine starting positions
        // offset[freq] will store where elements of frequency `freq` begin in flatBuckets
        vector<int> offset(n + 2, 0);
        for (int f = 1; f <= n; ++f) {
            offset[f + 1] = offset[f] + freqCounts[f];
        }

        // 4. Fill a single contiguous array of size `uniqueCount`
        // We use a copy of offset to track current write pointers for each bucket
        vector<int> writePos = offset; 
        vector<int> flatBuckets(uniqueCount);

        for (const auto& [num, freq] : freqMap) {
            flatBuckets[writePos[freq]++] = num;
        }

        // 5. Gather top K elements from the end of flatBuckets
        vector<int> result;
        result.reserve(k);

        // Traverse flatBuckets from highest frequency slots down to lowest
        int idx = uniqueCount - 1;
        while (result.size() < static_cast<size_t>(k) && idx >= 0) {
            result.push_back(flatBuckets[idx--]);
        }

        return result;
    }