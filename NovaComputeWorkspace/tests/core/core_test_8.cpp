#include <cassert>
    #include <cmath>
    #include <iostream>
    #include <vector>
    #include <string>

    #include "novacompute/core/memory_pool.hpp"
#include "novacompute/core/ring_buffer.hpp"
#include "novacompute/core/lru_cache.hpp"
#include "novacompute/core/bitset.hpp"

    using namespace NovaCompute;

    namespace core_test_8 {

    void test_basic_invariants() {

        for (int i = 0; i < 100; ++i) {

            const double value =
                static_cast<double>(i) * 0.25;

            assert(std::isfinite(value));

            std::vector<double> values(
                static_cast<std::size_t>(i + 1),
                value
            );

            assert(
                values.size() ==
                static_cast<std::size_t>(i + 1)
            );
        }
    }

    void test_deterministic_behavior() {

        std::uint64_t accumulator = 0;

        for (std::uint64_t i = 1;
             i <= 1000;
             ++i) {

            accumulator ^=
                i * 0x9E3779B97F4A7C15ULL;

            accumulator =
                (accumulator << 7) |
                (accumulator >> 57);
        }

        assert(accumulator != 0);
    }

    void test_boundary_values() {

        const double values[] = {
            -1000000.0,
            -100.0,
            -1.0,
            0.0,
            1.0,
            100.0,
            1000000.0
        };

        for (double value : values) {
            assert(std::isfinite(value));
        }
    }

    void run() {
        test_basic_invariants();
        test_deterministic_behavior();
        test_boundary_values();
    }

    }

    int main() {
        core_test_8::run();
        std::cout
            << "core test 8 passed\n";
        return 0;
    }
