#include "../include/token_bucket.h"
#include <algorithm>

TokenBucket::TokenBucket(int cap, int rate)
    : capacity(cap), refillRate(rate), tokens(cap), lastRefill(now()) {}

long long TokenBucket::now() const {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();
}

bool TokenBucket::allowRequest() {
    long long currentTime = now();
    long long elapsed = currentTime - lastRefill.load();

    // Refill tokens
    if (elapsed > 0) {
        int newTokens = (elapsed / 1000) * refillRate;
        if (newTokens > 0) {
            int updated = std::min(capacity, tokens.load() + newTokens);
            tokens.store(updated);
            lastRefill.store(currentTime);
        }
    }

    // Consume token atomically
    int expected = tokens.load();
    while (expected > 0) {
        if (tokens.compare_exchange_weak(expected, expected - 1)) {
            return true;
        }
    }
    return false;
}
