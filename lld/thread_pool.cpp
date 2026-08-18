/*
Architecture,Contention Level,Cache Locality,Typical Use Case

Central Synchronized Queue,High (Single Mutex),Poor to Moderate,"Standard interview problems, simple
batch processors"

Work-Stealing Deques,Extremely Low,Excellent (LIFO local),"Dynamic divide-and-conquer, asynchronous
runtimes"

Lock-Free MPMC Queue,Low (Atomic CAS),Moderate,"Ultra low-latency trading, game engines"

Actor Mailboxes,Isolated per Entity,High per Actor,"Distributed backends, concurrent state machines"

NUMA-Aware Multi-Queue,Minimal across nodes,High (Socket-bound),"High-throughput server engines,
database query executors"
*/

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <queue>
#include <random>
#include <thread>
#include <utility>
#include <vector>

class IThreadPool {
public:
    virtual ~IThreadPool() = default;
    virtual void submit(std::function<void()> task) = 0;
    virtual void shutdown() = 0;
};

class WorkQueueThreadPool : public IThreadPool {
private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> work_queue;
    std::mutex mut;
    std::condition_variable not_full_cv;
    std::condition_variable not_empty_cv;
    size_t capacity { 500 };
    bool stop_request { false };

public:
    WorkQueueThreadPool()
    {
        size_t num_threads = std::thread::hardware_concurrency();
        for (size_t i = 0; i < num_threads; i++) {
            workers.emplace_back([this] { worker_loop(); });
        }
    }

    ~WorkQueueThreadPool() { shutdown(); }

    void worker_loop()
    {
        while (true) {

            std::function<void()> task;
            {
                std::unique_lock lock(mut);

                not_empty_cv.wait(lock, [this] { return stop_request || !work_queue.empty(); });

                if (stop_request && work_queue.empty())
                    return;

                task = std::move(work_queue.front());

                work_queue.pop();

                not_full_cv.notify_one();
            }
            if (task)
                task();
        }
    }

    void submit(std::function<void()> task) override
    {
        std::unique_lock lock(mut);

        not_full_cv.wait(lock, [this] { return stop_request || work_queue.size() < capacity; });

        if (stop_request)
            return;

        work_queue.push(std::move(task));

        not_empty_cv.notify_one();
    }

    void shutdown() override
    {
        {
            std::lock_guard lock(mut);
            if (stop_request)
                return;
            stop_request = true;
        }

        not_full_cv.notify_all();
        not_empty_cv.notify_all();

        for (auto& t : workers) {
            if (t.joinable())
                t.join();
        }
        workers.clear();
    }
};

class WorkStealingDeque {
private:
    std::deque<std::function<void()>> deque_;
    mutable std::mutex mut_;

public:
    WorkStealingDeque() = default;

    void push(std::function<void()> task)
    {
        std::lock_guard lock(mut_);
        deque_.push_back(std::move(task));
    }

    bool pop(std::function<void()>& task)
    {
        std::lock_guard lock(mut_);
        if (deque_.empty())
            return false;
        task = std::move(deque_.back());
        deque_.pop_back();
        return true;
    }

    bool steal(std::function<void()>& task)
    {
        std::lock_guard lock(mut_);
        if (deque_.empty())
            return false;
        task = std::move(deque_.front());
        deque_.pop_front();
        return true;
    }

    bool empty() const
    {
        std::lock_guard lock(mut_);
        return deque_.empty();
    }
};

class WorkStealingThreadPool {
private:
    std::vector<std::thread> workers_;
    std::vector<std::unique_ptr<WorkStealingDeque>> queues_;
    std::atomic<bool> done_ { false };
    std::atomic<size_t> round_robin_idx_ { 0 };

    inline static thread_local WorkStealingDeque* local_queue_ { nullptr };
    inline static thread_local size_t worker_index_ { 0 };

    void worker_loop(size_t index)
    {
        worker_index_ = index;
        local_queue_ = queues_[index].get();
        size_t thread_count = queues_.size();

        std::minstd_rand rng(static_cast<unsigned int>(index + 1));
        std::uniform_int_distribution<size_t> dist(0, thread_count - 1);

        while (!done_.load(std::memory_order_relaxed)) {
            std::function<void()> task;

            // 1. Local pop (LIFO)
            if (local_queue_->pop(task)) {
                task();
                continue;
            }

            // 2. Steal (FIFO)
            bool stolen = false;
            size_t victim = dist(rng);
            for (size_t i = 0; i < thread_count; i++) {
                size_t target = (victim + i) % thread_count;
                if (target != index && queues_[target]->steal(task)) {
                    stolen = true;
                    break;
                }
            }

            if (stolen) {
                task();
            } else {
                std::this_thread::yield();
            }
        }

        std::function<void()> task;
        while (local_queue_->pop(task)) {
            task();
        }
    }

public:
    WorkStealingThreadPool(size_t thread_count = 0)
    {
        size_t num_threads
            = (thread_count > 0) ? thread_count : std::max(1u, std::thread::hardware_concurrency());

        queues_.reserve(num_threads);
        for (size_t i = 0; i < num_threads; i++) {
            queues_.push_back(std::make_unique<WorkStealingDeque>());
        }

        workers_.reserve(num_threads);
        for (size_t i = 0; i < num_threads; i++) {
            workers_.emplace_back([this, i] { worker_loop(i); });
        }
    }

    ~WorkStealingThreadPool() { shutdown(); }

    template <typename F> void submit(F&& f)
    {
        if (local_queue_) {
            local_queue_->push(std::forward<F>(f));
        } else {
            size_t idx = round_robin_idx_.fetch_add(1, std::memory_order_relaxed) % queues_.size();
            queues_[idx]->push(std::forward<F>(f));
        }
    }

    void shutdown()
    {
        if (!done_.exchange(true)) {
            for (auto& worker : workers_) {
                if (worker.joinable())
                    worker.join();
            }
        }
    }
};