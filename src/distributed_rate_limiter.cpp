#include "../include/distributed_rate_limiter.h"
#include <chrono>
#include <cstdlib>

bool DistributedRateLimiter::allow(const std::string& clientId) {
    long long now =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()
        ).count();

    std::string command =
        "redis-cli EVAL \"$(cat scripts/token_bucket.lua)\" 1 rate:" +
        clientId + " 100 10 " + std::to_string(now);

    int result = system(command.c_str());

    // Redis returns 0 for allow, non-zero for reject
    return result == 0;
}

