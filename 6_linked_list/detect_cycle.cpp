#include "ll.hpp"

bool hasCycle(ListNode* head)
{
    ListNode* fast = head;
    ListNode* slow = head;

    while (fast != nullptr) {
        if (fast->next) {
            fast = fast->next->next;
            slow = slow->next;
        } else {
            return false;
        }
        if (fast == slow) {
            return true;
        }
    }
    return false;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Empty list returns false")
{
    ListNode* head = nullptr;
    CHECK_FALSE(hasCycle(head));
}

TEST_CASE("Single node without cycle returns false")
{
    ListNode* head = new ListNode(1);
    CHECK_FALSE(hasCycle(head));
    freeList(head);
}

TEST_CASE("Single node with self-cycle returns true")
{
    ListNode* head = new ListNode(1);
    head->next = head; // Cycle to self
    CHECK(hasCycle(head));
    // Do not call freeList here as it would loop infinitely; manually delete or handle specially
    // For this specific test, we can just leak or break the cycle to free:
    head->next = nullptr;
    delete head;
}

TEST_CASE("Linear list (no cycle) returns false")
{
    ListNode* head = createList({ 1, 2, 3, 4, 5 });
    CHECK_FALSE(hasCycle(head));
    freeList(head);
}

TEST_CASE("Cycle at the end pointing to start returns true")
{
    ListNode* head = createList({ 1, 2, 3, 4, 5 });
    // Find tail
    ListNode* tail = head;
    while (tail->next != nullptr)
        tail = tail->next;
    tail->next = head; // Cycle: 5 -> 1

    CHECK(hasCycle(head));

    // Break cycle before freeing
    tail->next = nullptr;
    freeList(head);
}

TEST_CASE("Cycle in the middle returns true")
{
    ListNode* head = createList({ 1, 2, 3, 4, 5 });
    // Cycle: 5 -> 3 (node with value 3)
    ListNode* node3 = head->next->next;
    ListNode* tail = head;
    while (tail->next != nullptr)
        tail = tail->next;
    tail->next = node3;

    CHECK(hasCycle(head));

    // Break cycle
    tail->next = nullptr;
    freeList(head);
}

TEST_CASE("Two nodes with cycle returns true")
{
    ListNode* n1 = new ListNode(1);
    ListNode* n2 = new ListNode(2);
    n1->next = n2;
    n2->next = n1; // Cycle: 2 -> 1

    CHECK(hasCycle(n1));

    // Break and free
    n2->next = nullptr;
    delete n1;
    delete n2;
}

TEST_CASE("Two nodes without cycle returns false")
{
    ListNode* n1 = new ListNode(1);
    ListNode* n2 = new ListNode(2);
    n1->next = n2;
    n2->next = nullptr;

    CHECK_FALSE(hasCycle(n1));

    delete n1;
    delete n2;
}

#endif