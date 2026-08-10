package longestsubstrnorepeats

import "testing"

func TestLongestSubstringWithoutRepeatingCharacters(t *testing.T) {
	test_cases := []struct {
		input    string
		expected int
	}{
		{"zxyzxyz", 3},
		{"xxxx", 1},
		{"", 0},
		{"a", 1}, 
		{"abcdefghijklmnopqrstuvwxyz", 26},
		{"abcabcbb", 3},
		{"pwwkew", 3},
	}

	for _, test := range test_cases {
		t.Run("", func(t *testing.T) {
			actual := lengthOfLongestSubstring(test.input)
			if actual != test.expected {
				t.Errorf("TestCase: %s, Actual: %d, Expected: %d\n", test.input, actual, test.expected)
			}
		})
	}
}
