#include "../include/token_bucket.h"
#include <thread>
#include <vector>
#include <atomic>
#include <iostream>
#include <chrono>

static const int THREADS = 200;
static const int REQUESTS_PER_THREAD = 1000;

int main() {
    TokenBucket bucket(10000, 1000); // 10k capacity, 1k/sec

    std::atomic<int> allowed{0};
    std::atomic<int> rejected{0};

    auto start = std::chrono::steady_clock::now();

    auto worker = [&]() {
        for (int i = 0; i < REQUESTS_PER_THREAD; i++) {
            if (bucket.allowRequest())
                allowed++;
            else
                rejected++;
        }
    };

    std::vector<std::thread> threads;
    for (int i = 0; i < THREADS; i++)
        threads.emplace_back(worker);

    for (auto& t : threads)
        t.join();

    auto end = std::chrono::steady_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    std::cout << "====== STRESS TEST RESULTS ======\n";
    std::cout << "Threads: " << THREADS << "\n";
    std::cout << "Total Requests: " << THREADS * REQUESTS_PER_THREAD << "\n";
    std::cout << "Allowed: " << allowed.load() << "\n";
    std::cout << "Rejected: " << rejected.load() << "\n";
    std::cout << "Time Taken: " << duration << " ms\n";
    std::cout << "Throughput: "
              << (THREADS * REQUESTS_PER_THREAD * 1000LL / duration)
              << " req/sec\n";
}
