package buysellstock

func maxProfit(prices []int) int {
	if len(prices) < 2 {
		return 0
	}
	
	buy, maxProfit := 0, 0
	for i, price := range prices {
		if price < prices[buy] {
			buy = i
		}
		newProfit := price - prices[buy]
		if newProfit > maxProfit {
			maxProfit = newProfit
		}
	}
	return maxProfit
}
