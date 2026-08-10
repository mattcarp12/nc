#include <cassert>
#include <vector>

struct Node {
    int data;
    Node* next;
};

class LinkedList {
    Node* head_;
    Node* tail_;

    bool is_empty() { return (head_ == nullptr) && (tail_ == nullptr); }
    bool is_single() { return head_ == tail_; }

public:
    LinkedList()
        : head_(nullptr)
        , tail_(nullptr)
    {
    }

    int get(int index)
    {
        if (index < 0)
            return -1;

        Node* curr = head_;
        size_t idx = 0;
        while (idx < index) {
            if (curr == nullptr)
                return -1;
            curr = curr->next;
            idx++;
        }
        if (curr == nullptr)
            return -1;
        return curr->data;
    }

    void insertHead(int val)
    {
        // No matter the current state of the list, we always allocate a new node
        Node* new_node = new Node { val, nullptr };

        // Handle case of empty list
        if (is_empty()) {
            // No pointer linking, just simply set the head_ and tail_ handles
            head_ = new_node;
            tail_ = new_node;
        }

        // Handle case of several nodes (this also handles single-node case)
        else {
            new_node->next = head_;
            head_ = new_node;
        }
    }

    void insertTail(int val)
    {
        // Handle case of empty list
        if (is_empty()) {
            // we can re-use the insertHead function here - hehehe
            insertHead(val);
            return;
        }

        // Allocate a new node
        Node* new_node = new Node { val, nullptr };

        // Handle case of one or more nodes
        tail_->next = new_node;
        tail_ = new_node;
    }

    bool remove(int index)
    {
        if (index < 0)
            return false;

        if (is_empty())
            return false;

        // Handle head removal
        if (index == 0) {
            Node* tmp = head_;
            if (is_single()) // head and tail point to the same node, so null tail
                tail_ = nullptr;
            head_ = head_->next;
            delete tmp;
            return true;
        }

        Node* prev = nullptr;
        Node* curr = head_;
        int curr_idx = 0;
        while (curr_idx < index) {
            if (curr == nullptr) // we're out of bounds
                return false;
            prev = curr;
            curr = curr->next;
            curr_idx += 1;
        }

        if (curr == nullptr) // we're out of bounds
            return false;

        // curr points to node at index
        prev->next = curr->next;
        if (curr == tail_)
            tail_ = prev;

        delete curr;

        return true;
    }

    std::vector<int> getValues()
    {
        auto vals = std::vector<int>();
        Node* curr = head_;
        while (curr != nullptr) {
            vals.push_back(curr->data);
            curr = curr->next;
        }
        return vals;
    }
};

