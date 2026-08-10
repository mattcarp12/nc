struct ListNode {
    int val;
    ListNode* next;
    ListNode()
        : val(0)
        , next(nullptr)
    {
    }
    ListNode(int x)
        : val(x)
        , next(nullptr)
    {
    }
    ListNode(int x, ListNode* next)
        : val(x)
        , next(next)
    {
    }
};

bool hasCycle(ListNode* head)
{
    // Well the trick is to use two pointers:
    // a fast pointer (two steps), and a slow
    // pointer (one step). They will eventually
    // meet if there is a cycle. Because the gap
    // will grow by one on the "out" of a cycle,
    // and will shrink by one on the "in" of
    // a cycle.
    ListNode *slow = head, *fast = head;

    while (fast != nullptr) {
        if (fast->next == nullptr) {
            return false;
        }
        fast = fast->next->next;
        slow = slow->next;
        if (fast == slow) {
            return true;
        }
    }
    return false;
}