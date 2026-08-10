package binarysearch

import "testing"

func TestBinarySearch(t *testing.T) {
	test_cases := []struct {
		input_nums []int
		input_target int
		expected int
	} {
		{[]int{-1,0,2,4,6,8}, 4, 3},
		{[]int{-1,0,2,4,6,8}, 3, -1},
	}

	for _, test := range test_cases {
		t.Run("", func(t *testing.T) {
			actual := search(test.input_nums, test.input_target)
			if actual != test.expected {
				t.Errorf("Actual: %d, Expected: %d\n", actual, test.expected)
			}
		})
	}
}
