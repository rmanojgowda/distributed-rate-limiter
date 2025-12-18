#include "../include/rate_limiter.h"
#include <iostream>

int main() {
    RateLimiter limiter;

    for (int i = 1; i <= 120; i++) {
        if (limiter.allow("clientA")) {
            std::cout << "Request " << i << " ALLOWED\n";
        } else {
            std::cout << "Request " << i << " THROTTLED\n";
        }
    }

    return 0;
}
