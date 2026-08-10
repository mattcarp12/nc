#include <algorithm>
#include <cstddef>
#include <string>

int characterReplacement(std::string s, int k)
{
    size_t left = 0, maxCount = 0, maxLength = 0, freq[26] = { 0 };
    for (size_t right = 0; right < s.length(); right++) {
        freq[s[right] - 'A']++;
        maxCount = std::max(maxCount, freq[s[right] - 'A']);
        while ((right - left + 1) - maxCount > k) {
            freq[s[right] - 'A']--;
            left++;
        }
        maxLength = std::max(maxLength, right - left + 1);
    }
    return static_cast<int>(maxLength);
}