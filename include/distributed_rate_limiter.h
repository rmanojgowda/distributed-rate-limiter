#pragma once
#include <string>

class DistributedRateLimiter {
public:
    bool allow(const std::string& clientId);
};
