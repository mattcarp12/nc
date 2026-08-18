#include "ll.hpp"

ListNode* reverseList(ListNode* head)
{
    ListNode* prev = nullptr;
    while (head != nullptr) {
        ListNode* next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }

    return prev;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Reverse Linked List")
{
    SUBCASE("Empty list")
    {
        ListNode* head = nullptr;
        ListNode* reversed = reverseList(head);
        CHECK(reversed == nullptr);
    }

    SUBCASE("Single element list")
    {
        ListNode* head = createList({ 1 });
        ListNode* reversed = reverseList(head);

        CHECK(toVector(reversed) == std::vector<int> { 1 });
        freeList(reversed);
    }

    SUBCASE("Two elements list")
    {
        ListNode* head = createList({ 1, 2 });
        ListNode* reversed = reverseList(head);

        CHECK(toVector(reversed) == std::vector<int> { 2, 1 });
        freeList(reversed);
    }

    SUBCASE("Multiple elements list")
    {
        ListNode* head = createList({ 1, 2, 3, 4, 5 });
        ListNode* reversed = reverseList(head);

        CHECK(toVector(reversed) == std::vector<int> { 5, 4, 3, 2, 1 });
        freeList(reversed);
    }

    SUBCASE("List with duplicate and negative values")
    {
        ListNode* head = createList({ -3, 0, 2, 2, -3 });
        ListNode* reversed = reverseList(head);

        CHECK(toVector(reversed) == std::vector<int> { -3, 2, 2, 0, -3 });
        freeList(reversed);
    }
}

#endif