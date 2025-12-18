cmake_minimum_required(VERSION 3.10)
project(DistributedRateLimiter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "-O2 -pthread")

include_directories(include)

add_executable(rate_limiter
    src/main.cpp
    src/token_bucket.cpp
    src/rate_limiter.cpp
)
add_executable(stress_test
    tests/stress_test.cpp
    src/token_bucket.cpp
)
