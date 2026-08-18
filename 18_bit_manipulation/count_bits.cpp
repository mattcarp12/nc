
#include <vector>
using namespace std;

vector<int> countBits(int n)
{
    if (n == 0)
        return { 0 };
    vector<int> res(n + 1, 0);
    int offset = 1;
    res[1] = 1;
    for (int i = 2; i < n + 1; i++) {
        if (offset * 2 == i) {
            offset = i;
        }
        res[i] = 1 + res[i - offset];
    }
    return res;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Counting Bits")
{
    SUBCASE("Test Case 1")
    {
        vector<int> expected = { 0, 1, 1, 2, 1 };
        int n = 4;
        CHECK(countBits(n) == expected);
    }
}

#endif