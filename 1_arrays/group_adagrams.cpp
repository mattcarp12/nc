#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

vector<vector<string>> groupAnagrams(vector<string>& strs)
{
    auto anagramMap = unordered_map<string, vector<string>>();
    for (auto& str : strs) {
        // Create a 26-char string initialized with '\0' bytes
        std::string key(26, '\0');
        for (auto c : str) {
            key[c - 'a']++;
        }
        // Without move here, we're copying. It's better to move here
        // if we don't need the source string later. But when we use move,
        // we can't use a const reference in the for-loop.
        anagramMap[key].push_back(std::move(str));
    }
    auto res = vector<vector<string>>();
    for (auto& kv : anagramMap) {
        res.push_back(std::move(kv.second));
    }
    return res;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Group Anagrams")
{
    SUBCASE("Test Case 1")
    {
        std::vector<vector<string>> expected
            = { { "hat" }, { "act", "cat" }, { "stop", "pots", "tops" } };
        std::vector<string> strs = { "act", "pots", "tops", "cat", "stop", "hat" };
        CHECK(groupAnagrams(strs) == expected);
    }
}

#endif