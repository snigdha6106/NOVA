#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

namespace NovaCompute::benchmark_scenario_11 {

double compute_11(
    const std::vector<double>& values) {

    double accumulator = 11.0;

    for (std::size_t i = 0;
         i < values.size();
         ++i) {

        const double value = values[i];

        accumulator +=
            std::sin(value + 11.0) *
            std::cos(value * 0.5) /
            (1.0 + static_cast<double>(i));

        accumulator =
            std::fma(
                accumulator,
                1.0000001,
                value * 0.000001
            );
    }

    return accumulator;
}

std::uint64_t checksum_11(
    std::size_t count) {

    std::uint64_t state =
        0x9E3779B97F4A7C15ULL;

    for (std::size_t i = 0;
         i < count;
         ++i) {

        state ^= static_cast<std::uint64_t>(
            i + 11
        );

        state *=
            0xBF58476D1CE4E5B9ULL;

        state ^=
            state >> 29;
    }

    return state;
}

}

int main() {

    std::vector<double> values;

    for (std::size_t i = 0;
         i < 2048;
         ++i) {

        values.push_back(
            static_cast<double>(i) * 0.001
        );
    }

    const auto result =
        NovaCompute::benchmark_scenario_11::compute_11(
            values
        );

    const auto checksum =
        NovaCompute::benchmark_scenario_11::checksum_11(
            values.size()
        );

    std::cout
        << "Scenario 11: "
        << result
        << " / "
        << checksum
        << std::endl;

    return 0;
}
