package validparens

var parenMap = map[byte]byte{
	'}': '{',
	']': '[',
	')': '(',
}

func isValid(s string) bool {
	parenStack := make([]byte, 0, len(s))
	for i := range s {
		if openParen, isClosed := parenMap[s[i]]; isClosed {
			if len(parenStack) > 0 && parenStack[len(parenStack)-1] == openParen {
				// we have a match, so pop the stack
				parenStack = parenStack[:len(parenStack)-1]
			} else {
				// closed paren doesn't match open
				// not valid - so return false
				return false
			}
		} else {
			parenStack = append(parenStack, s[i])
		}
	}
	return len(parenStack) == 0
}
