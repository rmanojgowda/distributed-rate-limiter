#pragma once
#include "token_bucket.h"
#include <unordered_map>
#include <mutex>
#include <string>
#include <vector>

class RateLimiter {
private:
    static const int NUM_SHARDS = 16;

    struct Shard {
        std::unordered_map<std::string, TokenBucket*> buckets;
        std::mutex lock;
    };

    std::vector<Shard> shards;

    int getShardIndex(const std::string& clientId) const;

public:
    RateLimiter();
    bool allow(const std::string& clientId);
};

