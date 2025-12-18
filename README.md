# Distributed Rate Limiter (C++)

A high-performance distributed rate limiter built in C++ using
Token Bucket algorithm, sharded concurrency control, and Redis + Lua
for cross-node consistency.

## Features
- Token Bucket rate limiting
- Lock-free atomic operations
- Sharded design to reduce contention
- Redis + Lua for distributed coordination
- Stress tested up to ~2.3M req/sec

## Build & Run
```bash
mkdir build && cd build
cmake ..
make
./rate_limiter
./stress_test
