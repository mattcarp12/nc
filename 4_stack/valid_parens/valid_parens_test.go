package validparens

import "testing"

func TestValidParens(t *testing.T) {
	test_cases := []struct {
		input string
		expected bool
	} {
		{"[]", true},
		{"({[]})", true},
		{"(])", false},
		{"([{)", false},
	}

	for _, test := range test_cases {
		t.Run("", func(t *testing.T) {
			actual := isValid(test.input)
			if actual != test.expected {
				t.Errorf("TestCase: %v, Actual: %v, Expected: %v\n", test.input, actual, test.expected)
			} 
		})
	}
}