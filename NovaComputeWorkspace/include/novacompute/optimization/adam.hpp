#pragma once

#include "novacompute/optimization/gradient_descent.hpp"

namespace NovaCompute::optimization {

OptimizationResult adam(
    Objective objective,
    Gradient gradient,
    std::vector<double> initial,
    double learning_rate = 0.001,
    double beta1 = 0.9,
    double beta2 = 0.999,
    double epsilon = 1e-8,
    std::size_t max_iterations = 10000,
    double tolerance = 1e-8
);

}
