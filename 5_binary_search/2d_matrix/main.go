package dmatrix

func searchMatrix(matrix [][]int, target int) bool {
	// we need a way to convert this problem into a straight
	// binary search - likely involving modulus operation
	// to transform a (row,col) into a single index and then
	// back again.

	m := len(matrix)
	n := len(matrix[0])
	idx := func(i int) (int, int) {
		row := i / n
		col := i % n
		return row, col
	}

	left, right := 0, m*n-1

	for left <= right {
		mid := (left + right) / 2
		row, col := idx(mid)
		val := matrix[row][col]
		if val == target {
			return true
		} else if val < target {
			left = mid + 1
		} else {
			right = mid - 1
		}
	}
	return false
}
