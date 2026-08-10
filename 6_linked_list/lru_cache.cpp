

#include <cassert>
#include <cstddef>
#include <unordered_map>

class lru_deque {

public:
    struct node {
        node(int key, int val)
            : key(key)
            , val(val) { };
        int key;
        int val;
        node* next {};
        node* prev {};
    };
    lru_deque()
        : head_(-1, -1)
        , tail_(-1, -1)
    {
        head_.next = &tail_;
        head_.prev = nullptr;
        tail_.prev = &head_;
        tail_.next = nullptr;
    }
    size_t size() { return size_; }
    void push_tail(node* n)
    {
        bool existing = (n->next != nullptr && n->prev != nullptr);
        if (existing) {
            remove(n);
        } else {
            ++size_;
        }
        insert_tail(n);
    }

    int pop_head()
    {
        if (size_ == 0)
            return -1;
        node* old_head = head_.next;
        head_.next = old_head->next;
        old_head->next->prev = &head_;
        int key = old_head->key;
        delete old_head;
        --size_;
        return key;
    }

private:
    void remove(node* n)
    {
        n->prev->next = n->next;
        n->next->prev = n->prev;
        n->next = nullptr;
        n->prev = nullptr;
    }

    void insert_tail(node* n)
    {
        node* old_tail = tail_.prev;
        old_tail->next = n;
        n->prev = old_tail;
        n->next = &tail_;
        tail_.prev = n;
    }
    node head_;
    node tail_;
    size_t size_ {};
};

class LRUCache {
public:
    LRUCache(int capacity)
        : capacity_(static_cast<size_t>(capacity))
    {
    }

    int get(int key)
    {
        // get value from map
        auto it = map_.find(key);
        lru_value map_val;
        if (it == map_.end()) {
            return -1;
        } else {
            map_val = it->second;
        }

        // push to back of deque
        deque_.push_tail(map_val.n);

        // return value
        return map_val.n->val;
    }

    void put(int key, int value)
    {
        auto it = map_.find(key);
        if (it == map_.end()) {
            // If it's not already there, we need to check capacity,
            // if at capacity, then evict, and then insert into
            // the map and the deque
            if (deque_.size() == capacity_) {
                int evicted_key = deque_.pop_head();
                map_.erase(evicted_key);
            }
            auto* n = new lru_deque::node(key, value);
            deque_.push_tail(n);
            map_[key] = lru_value(n);
        } else {
            // if it is already there, we just need to update the
            // value in the deque node - no eviction required
            lru_value map_val = it->second;
            map_val.n->val = value;
            deque_.push_tail(map_val.n);
        }
    }

private:
    struct lru_value {
        lru_deque::node* n;
    };

    std::unordered_map<int, lru_value> map_;
    lru_deque deque_;
    size_t capacity_;
};
