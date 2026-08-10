## 1 Arrays

## 2. Two Pointers

## 3. Sliding Window

## 4. Stack

### Valid Parentheses
- Scan the string char by char: push opening brackets onto a stack, and on a closing bracket pop the stack and check it matches the expected opener (mismatch or empty pop → invalid). String is valid iff the stack is empty at the end (catches unclosed opens). 
- O(n) time / O(n) space; classic single-pass stack pattern. 
- Gotcha: let Some(x) = expr in an if let binds unconditionally unless it's a refutable pattern — doesn't act as a boolean check.

## 6. Linked List

### Implement Linked List
- API: get(index), delete(index), insertHead(val), insertTail(val)
- Make sure to consider edge cases: empty, single value, two value, n-value
- Consider each edge case for the different operations
- Delete(index) is most tricky

### Reverse Linked List
- Need two pointers plus a tmp in a while loop
- Write out the operation on paper then code

### Merge two 


## 17. Math and Geo

### Rotate Matrix
- Transpose and reverse rows. Must be in place.
- O(n^2) time / O(1) space
- Gotcha: When using iterators in rust, it borrows the object being iterated over, so can't mutate it. Iterate using indices.





## 18. Bit Manipulation

### Single Number (XOR)
- XOR every element together into an accumulator starting at 0; pairs cancel (x XOR x = 0), identity holds (x XOR 0 = x), so the running XOR of the whole array collapses to just the singleton. 
- O(n) time / O(1) space, one pass, no extra data structure.

### Hamming Weight / Number of 1 Bits 
— count set bits in an i32's bit pattern; loop while n != 0, check n & 1 each iteration, then shift. 
- Gotcha: must cast to u32 before shifting (n >>= 1) so it's a logical shift (fills with 0) instead of arithmetic (sign-extends with 1s on negative input → infinite/wrong loop). 
- O(32) ~ O(1) time, O(1) space.