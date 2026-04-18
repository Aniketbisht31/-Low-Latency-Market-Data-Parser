#include <iostream>
#include <boost/asio.hpp>
#include <boost/lockfree/queue.hpp>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>
#include "flatc_schema_generated.h"
#include "orderbook.h"
#include "benchmark.h"

using boost::asio::ip::udp;

const int PORT = 12345;
const int NUM_WORKERS = 4;

struct Packet {
    alignas(64) uint8_t data[1024];
    size_t length;
    uint64_t ts_recv;
};

boost::lockfree::queue<Packet, boost::lockfree::capacity<65536>> task_queue;
std::atomic<bool> running{true};
HFT::OrderBook ob;
HFT::Benchmark bench;

void worker_thread() {
    while (running || !task_queue.empty()) {
        Packet pkt;
        if (task_queue.pop(pkt)) {
            auto tick = HFT::GetTick(pkt.data);
            ob.update(tick->symbol()->str(), tick->price(), tick->volume(), static_cast<int8_t>(tick->side()));
            
            uint64_t ts_now = std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::high_resolution_clock::now().time_since_epoch()).count();
            bench.record(ts_now - pkt.ts_recv);
        }
    }
}

int main() {
    boost::asio::io_context io_context;
    udp::socket socket(io_context, udp::endpoint(udp::v4(), PORT));
    
    std::vector<std::jthread> workers;
    for (int i = 0; i < NUM_WORKERS; ++i) workers.emplace_back(worker_thread);

    std::cout << "HFT UDP Parser active on port " << PORT << "..." << std::endl;

    Packet current_pkt;
    while (running) {
        try {
            udp::endpoint remote_endpoint;
            current_pkt.length = socket.receive_from(boost::asio::buffer(current_pkt.data), remote_endpoint);
            current_pkt.ts_recv = std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::high_resolution_clock::now().time_since_epoch()).count();
            
            while (!task_queue.push(current_pkt)) {
                // Backpressure if queue full
            }
        } catch (std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            break;
        }
    }

    running = false;
    bench.save("benchmarks/results.csv");
    return 0;
}
