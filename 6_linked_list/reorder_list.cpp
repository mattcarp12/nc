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

/*

    Algorithm:
        1. Find midpoint of list - split into two
        2. Reverse the second linked list
        3. Merge the original and the reversed lists

    Edge Cases:
        1. Empty list - can return immediately
        2. Single list - can return immediately
        3. Two element list - can return immediately
        4. Three element list - The first element of the second list
            is the last element, i.e. the midpoint is the last element,
            i.e. the midpoint is not the middle element (n/2), it's the
            element after the middle element.
        5. Four element list - Midpoint is third element (i=2)

        For a 3 element list: 0->1->2
            - s=0, f=0
            - s=1, f=2

        For a 4 element list: 0->1->2->3
            - s=0, f=0
            - s=1, f=2
            - s=2, f=null

*/

void reorderList(ListNode* head)
{
    // use fast and slow pointers to find midpoint
    ListNode *fast = head, *slow = head, *mid = nullptr;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    if (fast == nullptr) {
        mid = slow;
    } else {
        mid = slow->next;
    }

    // Cut off the first list from the second
    ListNode* firstTail = head;
    while (firstTail->next != mid) {
        firstTail = firstTail->next;
    }
    firstTail->next = nullptr;

    // REVERSE Second list starting with mid
    ListNode* prev = nullptr;
    while (mid != nullptr) {
        ListNode* tmp = mid->next;
        mid->next = prev;
        prev = mid;
        mid = tmp;
    }

    // prev is the start of our second list
    // now we just merge them
    ListNode *list1 = head, *list2 = prev;

    // Create a "sentinel" node and append to that
    ListNode s;
    ListNode* curr = &s;
    bool flip = true;

    // Need to iterate through both lists, appending to 's'
    while (list1 != nullptr && list2 != nullptr) {
        if (flip) {
            ListNode* next1 = list1->next; // save first
            curr->next = list1;
            list1 = next1;
            flip = false;
        } else {
            ListNode* next2 = list2->next; // save first
            curr->next = list2;
            list2 = next2;
            flip = true;
        }
        curr = curr->next;
    }

    // Attach the remaining list direcly
    curr->next = (list1 != nullptr) ? list1 : list2;

    *head = *s.next;
}