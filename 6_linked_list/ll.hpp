#include <vector>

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

// Helper: Vector -> Linked List
ListNode* createList(const std::vector<int>& vals)
{
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int val : vals) {
        tail->next = new ListNode(val);
        tail = tail->next;
    }
    return dummy.next;
}

// Helper: Linked List -> Vector
std::vector<int> toVector(ListNode* head)
{
    std::vector<int> result;
    while (head != nullptr) {
        result.push_back(head->val);
        head = head->next;
    }
    return result;
}

// Helper: Free allocated nodes
void freeList(ListNode* head)
{
    while (head != nullptr) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}
