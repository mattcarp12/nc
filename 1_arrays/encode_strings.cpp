

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class Solution {
    static constexpr char magic = '#';

    std::string size_to_str(size_t s)
    {
        // Problem specifies 0<=strs[i].length < 200
        // So we only need to allocate 3 bytes here
        std::array<char, 3> buf = { static_cast<char>((s / 100) + '0'),
            static_cast<char>(((s / 10) % 10) + '0'), static_cast<char>((s % 10) + '0') };
        return std::string(buf.data(), 3);
    }

    size_t find_char(const std::string& s, char target, size_t start)
    {
        for (size_t i = start; i < s.size(); ++i) {
            if (s[i] == target) {
                return i;
            }
        }
        return std::string::npos; // Standard sentinel value for "not found"
    }

    size_t parse_len(const std::string& s, size_t start, size_t end)
    {
        size_t num = 0;
        for (size_t i = start; i < end; ++i) {
            num = num * 10 + (s[i] - '0'); // Accumulate base-10 digits
        }
        return num;
    }

public:
    std::string encode(std::vector<std::string>& strs)
    {
        std::string res;
        size_t total_chars = 0;
        for (const auto& str : strs) {
            total_chars += str.size();
        }
        total_chars += strs.size(); // add size of magic char
        // TODO - add size of substring sizes
        res.reserve(total_chars);
        for (const auto& str : strs) {
            res += size_to_str(str.size());
            res += magic;
            res += str;
        }
        return res;
    }

    std::vector<std::string> decode(std::string s)
    {
        std::vector<std::string> result;
        size_t i = 0;
        while (i < s.size()) {
            // get position of delimiter '#' starting from index i
            size_t magic_pos = find_char(s, magic, i);

            // parse the string length encode before the delimiter '#'
            size_t str_len = parse_len(s, i, magic_pos);

            // move pointer past '#' to start the payload
            i = magic_pos + 1;

            // extract str_len characters from input string and push to result
            result.push_back(std::string(s.data() + i, str_len));

            // jump pointer past payload to start of next item
            i += str_len;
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
        std::vector<std::string> input = { "Hello", "World" };
        CHECK(sol.decode(sol.encode(input)) == input);
    }

    SUBCASE("Test Case 2")
    {
        std::vector<std::string> input = { "" };
        CHECK(sol.decode(sol.encode(input)) == input);
    }

    SUBCASE("Test Case 3")
    {
        std::vector<std::string> input = {};
        CHECK(sol.decode(sol.encode(input)) == input);
    }

    SUBCASE("Test Case 4")
    {
        std::vector<std::string> input = { "Hello", "", "World", "" };
        CHECK(sol.decode(sol.encode(input)) == input);
    }
}

#endif