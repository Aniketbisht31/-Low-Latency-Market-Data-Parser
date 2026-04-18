#pragma once
#include <string>
#include <unordered_map>
#include <mutex>
#include <vector>
#include <algorithm>

namespace HFT {

struct Level {
    double price;
    double volume;
};

class OrderBook {
public:
    void update(const std::string& symbol, double price, double volume, int8_t side) {
        size_t shard_idx = std::hash<std::string>{}(symbol) % NUM_SHARDS;
        std::lock_guard<std::mutex> lock(mutexes_[shard_idx]);
        
        auto& book = books_[shard_idx][symbol];
        if (side == 0) { // Bid
            update_level(book.bids, price, volume);
        } else { // Ask
            update_level(book.asks, price, volume);
        }
    }

private:
    struct SymbolBook {
        std::vector<Level> bids;
        std::vector<Level> asks;
    };

    static constexpr size_t NUM_SHARDS = 64;
    std::unordered_map<std::string, SymbolBook> books_[NUM_SHARDS];
    std::mutex mutexes_[NUM_SHARDS];

    void update_level(std::vector<Level>& levels, double price, double volume) {
        auto it = std::find_if(levels.begin(), levels.end(), 
                              [price](const Level& l) { return l.price == price; });
        if (it != levels.end()) {
            if (volume == 0) levels.erase(it);
            else it->volume = volume;
        } else if (volume > 0) {
            levels.push_back({price, volume});
        }
    }
};

} // namespace HFT
