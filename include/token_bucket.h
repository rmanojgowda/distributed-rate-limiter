#pragma once
#include <atomic>
#include <chrono>

class TokenBucket {
private:
    int capacity;                     // Max tokens
    int refillRate;                   // Tokens added per second
    std::atomic<int> tokens;           // Current tokens
    std::atomic<long long> lastRefill; // Last refill timestamp

    long long now() const;             // Current time in ms

public:
    TokenBucket(int cap, int rate);
    bool allowRequest();               // Allow or reject request
};
