

#include <chrono>
#include <cstddef>
#include <deque>
#include <string>
#include <unordered_map>

class RateLimiter {
public:
    virtual ~RateLimiter() = default;

    // Now we pass the client ID so the limiter knows whose state to check
    virtual bool allowRequest(const std::string& client_id) = 0;
};

class LeakyBucketRateLimiter : public RateLimiter {
private:
    struct ClientState {
        size_t tokens { 0 };
        std::chrono::steady_clock::time_point last_request;
        ClientState()
            : last_request(std::chrono::steady_clock::now())
        {
        }
    };
    std::unordered_map<std::string, ClientState> clients;

    size_t capacity { 100 };
    size_t leak_rate { 1 };

public:
    LeakyBucketRateLimiter(size_t capacity, size_t leak_rate)
        : capacity(capacity)
        , leak_rate(leak_rate)
    {
    }

    bool allowRequest(const std::string& client_id) override
    {
        // Get current time
        auto now = std::chrono::steady_clock::now();

        // Fetch or create client
        auto [it, _] = clients.try_emplace(client_id);
        ClientState& cs = it->second;

        // Calculate elapsed time
        auto time_since_last_req_sec
            = std::chrono::duration_cast<std::chrono::seconds>(now - cs.last_request).count();
        cs.last_request = now;

        // Calculate leak
        size_t leak = time_since_last_req_sec * leak_rate;

        // Update token count
        if (leak > cs.tokens) {
            cs.tokens = 0;
        } else {
            cs.tokens = cs.tokens - leak;
        }

        // Evaluate request
        if (cs.tokens < capacity) {
            cs.tokens++;
            return true;
        } else {
            return false;
        }
    }
};

class SlidingWindowRateLimiter : public RateLimiter {
private:
    size_t capacity;
    size_t window;
    using ClientState = std::deque<std::chrono::steady_clock::time_point>;
    std::unordered_map<std::string, ClientState> clients;

public:
    SlidingWindowRateLimiter(size_t capacity, size_t window)
        : capacity(capacity)
        , window(window)
    {
    }

    bool allowRequest(const std::string& client_id) override
    {
        // Get current time
        auto now = std::chrono::steady_clock::now();

        // Fetch or create client
        auto [it, _] = clients.try_emplace(client_id);
        ClientState& cs = it->second;

        // Calculate "left" of window
        auto left = now - std::chrono::seconds(window);

        // Evict timestamps outside of window
        while (!cs.empty() && cs.front() < left) {
            cs.pop_front();
        }

        if (cs.size() >= capacity) {
            return false;
        } else {
            cs.push_back(now);
            return true;
        }
    }
};

#ifdef LOCAL
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include <chrono>
#include <thread>

TEST_CASE("LeakyBucketRateLimiter enforces capacity and leak rate")
{
    // Capacity of 3, leaking 1 token per second
    LeakyBucketRateLimiter limiter(3, 1);

    SUBCASE("Burst of requests up to capacity succeeds, the next fails")
    {
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == false);
    }

    SUBCASE("Bucket leaks over time, allowing new requests")
    {
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);

        std::this_thread::sleep_for(std::chrono::seconds(2));

        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == false);
    }

    SUBCASE("Multiple clients are tracked independently")
    {
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == false);
        CHECK(limiter.allowRequest("client_b") == true);
        CHECK(limiter.allowRequest("client_b") == true);
        CHECK(limiter.allowRequest("client_b") == true);
    }
}

TEST_CASE("SlidingWindowRateLimiter enforces capacity and leak rate")
{
    // Capacity of 3, with 3 second window
    SlidingWindowRateLimiter limiter(3, 3);

    SUBCASE("Burst of requests up to capacity succeeds, the next fails")
    {
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == false);
    }

    SUBCASE("Bucket leaks over time, allowing new requests")
    {
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);

        std::this_thread::sleep_for(std::chrono::seconds(2));

        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == false);
    }

    SUBCASE("Multiple clients are tracked independently")
    {
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == true);
        CHECK(limiter.allowRequest("client_a") == false);
        CHECK(limiter.allowRequest("client_b") == true);
        CHECK(limiter.allowRequest("client_b") == true);
        CHECK(limiter.allowRequest("client_b") == true);
    }
}
#endif