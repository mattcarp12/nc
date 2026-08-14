
#include <vector>
using namespace std;

vector<int> countBits(int n)
{
    if (n == 0)
        return { 0 };
    
    vector<int> res;
    res.reserve(n);
    res.push_back(0);
    res.push_back(1);

    for (int i = 2; i <= n; i = i + 2) {
        res.push_back(res[i >> 1]);
        if (i + 1 <= n) {
            res.push_back(res[i >> 1] + 1);
        }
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
        vector<int> expected = { 0, 1, 1, 2, 1 };
        int n = 4;
        CHECK(countBits(n) == expected);
    }
}

#endif