

#include <condition_variable>
#include <mutex>
class ReadWriteLock {
private:
    std::mutex mtx;
    std::condition_variable cv;
    int readers = 0;
    bool writer = false;
    int waiting_writers = 0;

public:
    ReadWriteLock() = default;

    // Shared Lock (Read)
    void lock_shared()
    {
        std::unique_lock lock(mtx);
        cv.wait(lock, [this]() { return !writer && waiting_writers == 0; });
        ++readers;
    }

    // Shared Unlock (Read)
    void unlock_shared()
    {
        std::unique_lock lock(mtx);
        --readers;
        if (readers == 0) {
            // Wake up waiting writers
            cv.notify_all();
        }
    }

    // Exclusive Lock (Write)
    void lock()
    {
        std::unique_lock lock(mtx);
        ++waiting_writers;

        // Wait until no active readers and no active writer
        cv.wait(lock, [this]() { return !writer && readers == 0; });
        --waiting_writers;
        writer = true;
    }

    // Exclusive Unlock (Write)
    void unlock()
    {
        std::unique_lock lock(mtx);
        writer = false;
        // Notify both waiting readers and writers
        cv.notify_all();
    }
};