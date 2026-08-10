package valid_palindrome

func isPalindrome(s string) bool {
	p1, p2 := 0, len(s)-1
	for p2 > p1 {
		if !isAlphanumeric(s[p1]) {
			p1 += 1
			continue
		}
		if !isAlphanumeric(s[p2]) {
			p2 -= 1
			continue
		}
		c1, c2 := s[p1], s[p2]
		if isAlpha(c1) {
			c1 = toLower(c1)
		}
		if isAlpha(c2) {
			c2 = toLower(c2)
		}
		if c1 != c2 {
			return false
		}
		p1 += 1
		p2 -= 1
	}

	return true
}

func isAlphanumeric(c byte) bool {
	ret := (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')
	return ret
}

func isAlpha(c byte) bool {
	ret := (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
	return ret
}

func toLower(c byte) byte {
	if c >= 'A' && c <= 'Z' {
		return c + 'a' - 'A'
	} else {
		return c
	}
}
