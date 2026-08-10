package buysellstock

import "testing"

func TestBuySellStock(t *testing.T) {
	test_cases := []struct {
		input    []int
		expected int
	}{
		{[]int{10, 8, 7, 5, 2}, 0},
		{[]int{10, 1, 5, 6, 7, 1}, 6},
		{[]int{2,1,2,1,0,1,2}, 2},
	}

	for _, test := range test_cases {
		t.Run("", func(t *testing.T) {
			actual := maxProfit(test.input)
			if actual != test.expected {
				t.Errorf("Test Case: %v, Actual: %v, Expected: %v\n", test.input, actual, test.expected)
			}
		})
	}
}
