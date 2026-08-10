package two_sum_2

import "testing"

func TestTwoSum2(t *testing.T) {
	tests := []struct {
		input_nums   []int
		input_target int
		expected     []int
	}{
		{[]int{1, 2, 3}, 3, []int{1, 2}},
	}

	for _, test := range tests {
		t.Run("", func(t *testing.T) {
			actual := twoSum(test.input_nums, test.input_target)
			if actual[0] != test.expected[0] || actual[1] != test.expected[1] {
				t.Fatalf("Input: %v, Actual: %v, Expected: %v\n", test.input_nums, actual, test.expected)
			}
		})
	}
}
