#include "linked_list.cpp"
#include <iostream>

void print(const std::vector<int>& values)
{
    std::cout << "[ ";
    for (int x : values)
        std::cout << x << " ";
    std::cout << "]\n";
}

void assertValues(LinkedList& list, std::vector<int> expected)
{
    std::vector<int> actual = list.getValues();

    print(actual);

    assert(actual == expected);
}

int main()
{
    // Test 1: Empty list
    {
        LinkedList list;

        assertValues(list, {});

        assert(list.get(0) == -1);
        assert(list.remove(0) == false);
    }

    // Test 2: Insert head
    {
        LinkedList list;

        list.insertHead(3);
        assertValues(list, { 3 });

        list.insertHead(2);
        assertValues(list, { 2, 3 });

        list.insertHead(1);
        assertValues(list, { 1, 2, 3 });
    }

    // Test 3: Insert tail
    {
        LinkedList list;

        list.insertTail(1);
        assertValues(list, { 1 });

        list.insertTail(2);
        assertValues(list, { 1, 2 });

        list.insertTail(3);
        assertValues(list, { 1, 2, 3 });
    }

    // Test 4: Get
    {
        LinkedList list;

        list.insertTail(10);
        list.insertTail(20);
        list.insertTail(30);

        assert(list.get(0) == 10);
        assert(list.get(1) == 20);
        assert(list.get(2) == 30);

        // Out of bounds
        assert(list.get(3) == -1);
        assert(list.get(-1) == -1);
    }

    // Test 5: Remove head
    {
        LinkedList list;

        list.insertTail(1);
        list.insertTail(2);
        list.insertTail(3);

        assert(list.remove(0));
        assertValues(list, { 2, 3 });
    }

    // Test 6: Remove middle
    {
        LinkedList list;

        list.insertTail(1);
        list.insertTail(2);
        list.insertTail(3);

        assert(list.remove(1));
        assertValues(list, { 1, 3 });
    }

    // Test 7: Remove tail
    {
        LinkedList list;

        list.insertTail(1);
        list.insertTail(2);
        list.insertTail(3);

        assert(list.remove(2));
        assertValues(list, { 1, 2 });
    }

    // Test 8: Remove only node
    {
        LinkedList list;

        list.insertHead(42);

        assert(list.remove(0));
        assertValues(list, {});

        // Important: list should still work after becoming empty
        list.insertTail(100);
        assertValues(list, { 100 });
    }

    // Test 9: Remove invalid index
    {
        LinkedList list;

        list.insertTail(1);
        list.insertTail(2);

        assert(!list.remove(-1));
        assert(!list.remove(2));

        assertValues(list, { 1, 2 });
    }

    std::cout << "All tests passed!\n";

    return 0;
}