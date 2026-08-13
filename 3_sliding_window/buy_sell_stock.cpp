#include <algorithm>
#include <vector>

using namespace std;

int maxProfit(vector<int>& prices)
{
    int maxProfit{0}, buy{0};
    for (int i = 0; i < prices.size(); i++) {
        if (prices[i] < prices[buy]) {
            buy = i;
        }
        maxProfit = max(maxProfit, prices[i] - prices[buy]);
    }
    return maxProfit;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Valid Anagrams")
{
    SUBCASE("Test Case 1")
    {
        int maxProf = 6;
        vector<int> prices = { 10, 1, 5, 6, 7, 1 };
        CHECK(maxProfit(prices) == maxProf);
    }

    SUBCASE("Test Case 2")
    {
        int maxProf = 0;
        vector<int> prices = { 10, 8, 7, 5, 2 };
        CHECK(maxProfit(prices) == maxProf);
    }
}

#endif