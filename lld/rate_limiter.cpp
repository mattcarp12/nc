#include <bits/chrono.h>
#include <chrono>
#include <cstdint>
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
    // Each client has a bucket. When a request comes in,
    // get the bucket's current number of tokens,
    // subtract (now - last_request) * leak_rate from tokens,
    // and add one token to the bucket

private:
    struct ClientState {
        uint32_t bucket { 0 };
        std::chrono::steady_clock::time_point last_request;
        ClientState()
            : last_request(std::chrono::steady_clock::now())
        {
        }
    };
    std::unordered_map<std::string, ClientState> clients;
    uint32_t capacity { 100 };
    uint32_t leak_rate { 1 };

public:
    LeakyBucketRateLimiter(uint32_t capacity, uint32_t leak_rate)
        : capacity(capacity)
        , leak_rate(leak_rate)
    {
    }

    bool allowRequest(const std::string& client_id) override
    {
        auto now = std::chrono::steady_clock::now();

        auto [it, _] = clients.try_emplace(client_id);
        ClientState& cs = it->second;

        // Subtrack leak from bucket
        auto leak = leak_rate
            * (std::chrono::duration_cast<std::chrono::seconds>(now - cs.last_request)).count();
        if (cs.bucket < leak) {
            cs.bucket = 0;
        } else {
            cs.bucket -= leak;
        }

        // Update last request
        cs.last_request = now;

        // Evaluate the request
        if (cs.bucket < capacity) {
            cs.bucket++;
            return true;
        } else {
            return false;
        }
    }
};

using namespace std::chrono_literals;

class SlidingWindowRateLimiter : public RateLimiter {
    /*
        - Each client has a deque which tracks each request that has been made recently
        - When a new request comes in, chop off the head of the deque of all requests
        before the "left" of the window
        - Count the number of requests in the window and compare to the limit
    */

private:
    std::chrono::seconds window { 60s };
    uint32_t limit { 100 };
    using ClientState = std::deque<std::chrono::steady_clock::time_point>;
    std::unordered_map<std::string, ClientState> clients;

public:
    SlidingWindowRateLimiter(std::chrono::seconds window, uint32_t limit)
        : window(window)
        , limit(limit)
    {
    }

    bool allowRequest(const std::string& client_id) override
    {
        auto now = std::chrono::steady_clock::now();

        auto [it, _] = clients.try_emplace(client_id);
        auto& cs = it->second;

        while (!cs.empty() && cs.front() <= (now - window)) {
            cs.pop_front();
        }

        if (cs.size() < limit) {
            cs.push_back(now);
            return true;
        } else {
            return false;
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
    SlidingWindowRateLimiter limiter(3s, 3);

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