#include "novacompute/core/bitset.hpp"

#include <stdexcept>
#include <bit>

namespace NovaCompute::core {

DynamicBitset::DynamicBitset(std::size_t bits)
    : words_((bits + WORD_BITS - 1) / WORD_BITS),
      bit_count_(bits) {}

void DynamicBitset::check(std::size_t index) const {
    if (index >= bit_count_) {
        throw std::out_of_range("bit index out of range");
    }
}

void DynamicBitset::set(std::size_t index) {
    check(index);
    words_[index / WORD_BITS] |=
        (1ULL << (index % WORD_BITS));
}

void DynamicBitset::reset(std::size_t index) {
    check(index);
    words_[index / WORD_BITS] &=
        ~(1ULL << (index % WORD_BITS));
}

void DynamicBitset::flip(std::size_t index) {
    check(index);
    words_[index / WORD_BITS] ^=
        (1ULL << (index % WORD_BITS));
}

bool DynamicBitset::test(std::size_t index) const {
    check(index);

    return (
        words_[index / WORD_BITS] &
        (1ULL << (index % WORD_BITS))
    ) != 0;
}

std::size_t DynamicBitset::count() const {
    std::size_t result = 0;

    for (auto word : words_) {
        result += static_cast<std::size_t>(
            __builtin_popcountll(word)
        );
    }

    return result;
}

std::size_t DynamicBitset::size() const noexcept {
    return bit_count_;
}

void DynamicBitset::clear() {
    for (auto& word : words_) {
        word = 0;
    }
}

}
