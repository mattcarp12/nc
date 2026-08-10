#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

bool isAnagram(std::string s, std::string t)
{
    if (s.size() != t.size())
        return false;
    std::array<uint32_t, 26> freqs {};
    for (size_t i = 0; i < s.size(); i++) {
        freqs[s[i] - 'a']++;
        freqs[t[i] - 'a']--;
    }
    for (size_t i = 0; i < 26; i++) {
        if (freqs[i] != 0)
            return false;
    }

    return true;
}