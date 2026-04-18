#include "benchmark.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numeric>

namespace HFT {

void Benchmark::record(uint64_t latency_ns) {
    std::lock_guard<std::mutex> lock(mutex_);
    latencies_.push_back(latency_ns);
}

void Benchmark::save(const std::string& filename) {
    std::ofstream fs(filename);
    if (!fs.is_open()) {
        std::cerr << "Could not open " << filename << " for writing." << std::endl;
        return;
    }
    
    fs << "latency_ns\n";
    for (auto l : latencies_) fs << l << "\n";
    
    if (latencies_.empty()) return;

    std::sort(latencies_.begin(), latencies_.end());
    double avg = std::accumulate(latencies_.begin(), latencies_.end(), 0.0) / latencies_.size();
    uint64_t p50 = latencies_[latencies_.size() / 2];
    uint64_t p99 = latencies_[latencies_.size() * 99 / 100];

    std::cout << "\n--- Benchmark Results ---" << std::endl;
    std::cout << "Mean: " << avg << " ns" << std::endl;
    std::cout << "p50:  " << p50 << " ns" << std::endl;
    std::cout << "p99:  " << p99 << " ns" << std::endl;
    std::cout << "Saved results to " << filename << std::endl;
}

} // namespace HFT
