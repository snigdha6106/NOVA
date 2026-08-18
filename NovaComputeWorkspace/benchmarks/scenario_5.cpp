#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

namespace NovaCompute::benchmark_scenario_5 {

double compute_5(
    const std::vector<double>& values) {

    double accumulator = 5.0;

    for (std::size_t i = 0;
         i < values.size();
         ++i) {

        const double value = values[i];

        accumulator +=
            std::sin(value + 5.0) *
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

std::uint64_t checksum_5(
    std::size_t count) {

    std::uint64_t state =
        0x9E3779B97F4A7C15ULL;

    for (std::size_t i = 0;
         i < count;
         ++i) {

        state ^= static_cast<std::uint64_t>(
            i + 5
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
        NovaCompute::benchmark_scenario_5::compute_5(
            values
        );

    const auto checksum =
        NovaCompute::benchmark_scenario_5::checksum_5(
            values.size()
        );

    std::cout
        << "Scenario 5: "
        << result
        << " / "
        << checksum
        << std::endl;

    return 0;
}
