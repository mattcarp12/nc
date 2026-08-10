package valid_palindrome

import "testing"

func TestIsPalindrome(t *testing.T) {
	type test_case struct {
		input    string
		expected bool
	}

	tests := []test_case{
		{"foobar", false},
		{"hannah", true},
		{"Was it a car or a cat I saw?", true},
	}

	for _, test := range tests {
		actual := isPalindrome(test.input)
		if actual != test.expected {
			t.Errorf("Input: %s, Expected: %v, Actual: %v\n", test.input, test.expected, actual)
		}
	}
}

func TestToLower(t *testing.T) {
	type test_case struct {
		input    byte
		expected byte
	}

	tests := []test_case{
		{'a', 'a'},
		{'A', 'a'},
	}

	for _, test := range tests {
		actual := toLower(test.input)
		if actual != test.expected {
			t.Errorf("Expected: %v, Actual: %v\n", test.expected, actual)
		}
	}
}
