#include "ll.hpp"

ListNode* mergeTwoLists(ListNode* list1, ListNode* list2)
{
    ListNode s(-1);
    ListNode* curr = &s;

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
    curr->next = list1 ? list1 : list2;
    
    return s.next;
}

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("Reverse Linked List")
{
    SUBCASE("Empty lists")
    {
        ListNode* list1 = nullptr;
        ListNode* list2 = nullptr;
        ListNode* merged = mergeTwoLists(list1, list2);
        CHECK(merged == nullptr);
    }

    SUBCASE("Single element lists")
    {
        ListNode* list1 = createList({ 1 });
        ListNode* list2 = createList({ 2 });
        ListNode* merged = mergeTwoLists(list1, list2);

        CHECK(toVector(merged) == std::vector<int> { 1, 2 });
        freeList(merged);
    }

    SUBCASE("Multiple elements list")
    {
        ListNode* list1 = createList({ 1, 3, 5 });
        ListNode* list2 = createList({ 2, 4 });
        ListNode* merged = mergeTwoLists(list1, list2);

        CHECK(toVector(merged) == std::vector<int> { 1, 2, 3, 4, 5 });
        freeList(merged);
    }

    SUBCASE("List with duplicate values")
    {
        ListNode* list1 = createList({ 1, 1, 5 });
        ListNode* list2 = createList({ 2, 4, 4 });
        ListNode* merged = mergeTwoLists(list1, list2);

        CHECK(toVector(merged) == std::vector<int> { 1, 1, 2, 4, 4, 5 });
        freeList(merged);
    }
}

#endif