#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace NovaCompute::crypto {

class SHA256 {
public:
    SHA256();

    void update(
        const std::uint8_t* data,
        std::size_t length
    );

    void update(const std::string& text);

    std::array<std::uint8_t, 32> digest();

    std::string hex_digest();

    void reset();

private:
    std::array<std::uint32_t, 8> state_;
    std::array<std::uint8_t, 64> buffer_;
    std::uint64_t bit_count_;
    std::size_t buffer_size_;

    void transform(
        const std::uint8_t* block
    );
};

}
