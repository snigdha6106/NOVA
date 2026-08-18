#pragma once

#include <cstddef>
#include <vector>

namespace NovaCompute::core {

class DynamicBitset {
public:
    explicit DynamicBitset(std::size_t bits);

    void set(std::size_t index);
    void reset(std::size_t index);
    void flip(std::size_t index);

    bool test(std::size_t index) const;

    std::size_t count() const;
    std::size_t size() const noexcept;

    void clear();

private:
    std::vector<unsigned long long> words_;
    std::size_t bit_count_;

    static constexpr std::size_t WORD_BITS = 64;

    void check(std::size_t index) const;
};

}
