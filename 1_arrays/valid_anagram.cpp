
#include <array>
#include <cstddef>
#include <string>

bool isAnagram(std::string s, std::string t)
{
    if (s.size() != t.size()) {
        return false;
    }

    std::array<size_t, 26> counts{0};
    for (size_t i = 0; i < s.size(); ++i) {
        counts[s[i]-'a']++;
        counts[t[i]-'a']--;
    }

    for (size_t i = 0; i < 26; ++i) {
        if (counts[i] != 0) return false;
    }
    return true;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Valid Anagrams")
{
    SUBCASE("Test Case 1")
    {
        bool expected = true;
        auto s = "racecar";
        auto t = "carrace";
        CHECK(isAnagram(s, t) == expected);
    }

    SUBCASE("Test Case 2")
    {
        bool expected = false;
        auto s = "jar";
        auto t = "jam";
        CHECK(isAnagram(s, t) == expected);
    }

    SUBCASE("Test Case 3")
    {
        bool expected = false;
        auto s = "a";
        auto t = "";
        CHECK(isAnagram(s, t) == expected);
    }

    SUBCASE("Test Case 4")
    {
        bool expected = true;
        auto s = "";
        auto t = "";
        CHECK(isAnagram(s, t) == expected);
    }
}

#endif