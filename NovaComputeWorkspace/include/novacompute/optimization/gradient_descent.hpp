#pragma once

#include <cstddef>
#include <functional>
#include <vector>

namespace NovaCompute::optimization {

using Objective =
    std::function<double(
        const std::vector<double>&
    )>;

using Gradient =
    std::function<std::vector<double>(
        const std::vector<double>&
    )>;

struct OptimizationResult {
    std::vector<double> parameters;
    double objective;
    std::size_t iterations;
    bool converged;
};

OptimizationResult gradient_descent(
    Objective objective,
    Gradient gradient,
    std::vector<double> initial,
    double learning_rate,
    std::size_t max_iterations,
    double tolerance = 1e-8
);

OptimizationResult momentum_descent(
    Objective objective,
    Gradient gradient,
    std::vector<double> initial,
    double learning_rate,
    double momentum,
    std::size_t max_iterations,
    double tolerance = 1e-8
);

}
