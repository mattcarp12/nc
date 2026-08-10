package binarysearch

func search(nums []int, target int) int {
	if len(nums) == 0 {
		return -1
	} 

	left, right := 0, len(nums)-1

	for left <= right {
		mid := (left + right) / 2
		val := nums[mid]
		if val == target {
			return mid
		} else if val < target {
			left = mid + 1
		} else {
			right = mid - 1
		}
	}
	return -1
}