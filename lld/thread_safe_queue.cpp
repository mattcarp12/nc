#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <queue>

template <typename T> class BoundedThreadSafeQueue {
private:
    std::mutex mut;
    std::queue<T> q;
    std::condition_variable cv_not_full;
    std::condition_variable cv_not_empty;
    bool stop { false };
    size_t capacity { 500 };

public:
    BoundedThreadSafeQueue(size_t capacity)
        : capacity(capacity)
    {
    }

    // Delete copy constructors
    BoundedThreadSafeQueue(BoundedThreadSafeQueue&) = delete;
    BoundedThreadSafeQueue& operator=(BoundedThreadSafeQueue&) = delete;

    bool push(T item)
    {
        std::unique_lock lock(mut);

        cv_not_full.wait(lock, [this] { stop || (q.size() < capacity); });

        if (stop)
            return false;

        q.push(std::move(item));
        cv_not_empty.notify_one();
        return true;
    }

    bool pop(T& item)
    {
        std::unique_lock lock(mut);

        cv_not_empty.wait(lock, [this] { stop || !q.empty(); });

        if (stop && q.empty())
            return false;

        item = std::move(q.front());
        q.pop();

        cv_not_full.notify_one();
        return true;
    }

    void shutdown()
    {
        {
            std::lock_guard lock(mut);
            stop = true;
        }
        cv_not_full.notify_all();
        cv_not_empty.notify_all();
    }
};

/*
    EXTENSIONS:
    - Thread pool
    - Returning results (futures & promises)
    - Batch pop
*/