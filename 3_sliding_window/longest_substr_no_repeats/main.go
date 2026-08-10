package longestsubstrnorepeats

func lengthOfLongestSubstring(s string) int {
	charSet := map[byte]struct{}{}
	longest := 0
	subStart := 0

	// If current char is in the set, then increment subStart until
	// reach current char, deleting from charSet along the way

	for i := range s {
		curr := s[i]
		if _, inSet := charSet[curr]; !inSet {
			// If currnet character is not in the set then add it
			charSet[curr] = struct{}{}
			// Check if new longest
			if len(charSet) > longest {
				longest = len(charSet)
			}
		} else {
			for s[subStart] != curr {
				delete(charSet, s[subStart])
				subStart += 1
			}
			// At this point, s[subStart] == curr, so we increment one more
			subStart += 1
		}
	}

	return longest
}
