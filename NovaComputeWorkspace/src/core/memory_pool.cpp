#include "novacompute/core/memory_pool.hpp"

#include <stdexcept>
#include <algorithm>

namespace NovaCompute::core {

MemoryPool::MemoryPool(
    std::size_t block_size,
    std::size_t initial_blocks)
    : block_size_(block_size) {

    if (block_size == 0) {
        throw std::invalid_argument("block size must be positive");
    }

    blocks_.reserve(initial_blocks);

    for (std::size_t i = 0; i < initial_blocks; ++i) {
        blocks_.push_back({
            std::vector<unsigned char>(block_size_),
            false
        });
    }
}

void* MemoryPool::allocate() {
    std::lock_guard<std::mutex> lock(mutex_);

    for (auto& block : blocks_) {
        if (!block.occupied) {
            block.occupied = true;
            return block.storage.data();
        }
    }

    blocks_.push_back({
        std::vector<unsigned char>(block_size_),
        true
    });

    return blocks_.back().storage.data();
}

void MemoryPool::release(void* ptr) {
    if (!ptr) {
        return;
    }

    std::lock_guard<std::mutex> lock(mutex_);

    for (auto& block : blocks_) {
        if (block.storage.data() == ptr) {
            block.occupied = false;
            return;
        }
    }

    throw std::invalid_argument("pointer does not belong to pool");
}

std::size_t MemoryPool::block_size() const noexcept {
    return block_size_;
}

std::size_t MemoryPool::capacity() const noexcept {
    std::lock_guard<std::mutex> lock(mutex_);
    return blocks_.size();
}

std::size_t MemoryPool::available() const noexcept {
    std::lock_guard<std::mutex> lock(mutex_);

    return std::count_if(
        blocks_.begin(),
        blocks_.end(),
        [](const Block& block) {
            return !block.occupied;
        }
    );
}

void MemoryPool::clear() {
    std::lock_guard<std::mutex> lock(mutex_);

    for (auto& block : blocks_) {
        block.occupied = false;
    }
}

}
