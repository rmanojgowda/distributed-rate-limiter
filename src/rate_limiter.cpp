#include "../include/rate_limiter.h"
#include <functional>

RateLimiter::RateLimiter() : shards(NUM_SHARDS) {}

int RateLimiter::getShardIndex(const std::string& clientId) const {
    std::hash<std::string> hasher;
    return hasher(clientId) % NUM_SHARDS;
}

bool RateLimiter::allow(const std::string& clientId) {
    int shardIndex = getShardIndex(clientId);
    Shard& shard = shards[shardIndex];

    std::lock_guard<std::mutex> guard(shard.lock);

    if (shard.buckets.find(clientId) == shard.buckets.end()) {
        shard.buckets[clientId] = new TokenBucket(100, 10);
    }

    return shard.buckets[clientId]->allowRequest();
}
