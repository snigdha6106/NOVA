#pragma once

#include <cstddef>
#include <vector>
#include <stdexcept>

namespace NovaCompute::core {

template <typename T>
class RingBuffer {
public:
    explicit RingBuffer(std::size_t capacity)
        : data_(capacity), head_(0), size_(0) {
        if (capacity == 0) {
            throw std::invalid_argument("capacity must be positive");
        }
    }

    bool push(const T& value) {
        if (full()) {
            return false;
        }

        data_[(head_ + size_) % data_.size()] = value;
        ++size_;
        return true;
    }

    bool push(T&& value) {
        if (full()) {
            return false;
        }

        data_[(head_ + size_) % data_.size()] = std::move(value);
        ++size_;
        return true;
    }

    bool pop(T& value) {
        if (empty()) {
            return false;
        }

        value = std::move(data_[head_]);
        head_ = (head_ + 1) % data_.size();
        --size_;
        return true;
    }

    const T& front() const {
        if (empty()) {
            throw std::out_of_range("buffer is empty");
        }

        return data_[head_];
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    bool full() const noexcept {
        return size_ == data_.size();
    }

    std::size_t size() const noexcept {
        return size_;
    }

    std::size_t capacity() const noexcept {
        return data_.size();
    }

private:
    std::vector<T> data_;
    std::size_t head_;
    std::size_t size_;
};

}
