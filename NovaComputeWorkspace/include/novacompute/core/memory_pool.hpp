#pragma once

#include <cstddef>
#include <vector>
#include <mutex>

namespace NovaCompute::core {

class MemoryPool {
public:
    explicit MemoryPool(std::size_t block_size,
                        std::size_t initial_blocks = 32);

    void* allocate();
    void release(void* ptr);

    std::size_t block_size() const noexcept;
    std::size_t capacity() const noexcept;
    std::size_t available() const noexcept;

    void clear();

private:
    struct Block {
        std::vector<unsigned char> storage;
        bool occupied;
    };

    std::size_t block_size_;
    std::vector<Block> blocks_;
    mutable std::mutex mutex_;
};

}
