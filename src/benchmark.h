#pragma once
#include <vector>
#include <string>
#include <mutex>
#include <cstdint>

namespace HFT {

class Benchmark {
public:
    void record(uint64_t latency_ns);
    void save(const std::string& filename);

private:
    std::vector<uint64_t> latencies_;
    std::mutex mutex_;
};

} // namespace HFT
