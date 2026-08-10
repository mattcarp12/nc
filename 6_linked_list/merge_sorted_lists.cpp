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

ListNode* mergeTwoLists(ListNode* list1, ListNode* list2)
{
    // Create a "sentinel" node and append to that
    ListNode s;
    ListNode* curr = &s;

    // Need to iterate through both lists, appending to 's'
    while (list1 != nullptr && list2 != nullptr) {
        if (list1->val < list2->val) {
            curr->next = list1;
            list1 = list1->next;
        } else {
            curr->next = list2;
            list2 = list2->next;
        }
        curr = curr->next;
    }

    // Attach the remaining list direcly
    curr->next = (list1 != nullptr) ? list1 : list2;

    return s.next;
}