#include "novacompute/optimization/gradient_descent.hpp"

#include <cmath>
#include <stdexcept>

namespace NovaCompute::optimization {

namespace {

double squared_norm(
    const std::vector<double>& values) {

    double result = 0.0;

    for (double value : values) {
        result += value * value;
    }

    return result;
}

}

OptimizationResult gradient_descent(
    Objective objective,
    Gradient gradient,
    std::vector<double> parameters,
    double learning_rate,
    std::size_t max_iterations,
    double tolerance) {

    if (learning_rate <= 0.0) {
        throw std::invalid_argument(
            "learning rate must be positive"
        );
    }

    double value = objective(parameters);

    for (std::size_t iteration = 0;
         iteration < max_iterations;
         ++iteration) {

        const auto direction =
            gradient(parameters);

        if (direction.size() !=
            parameters.size()) {

            throw std::invalid_argument(
                "gradient dimension mismatch"
            );
        }

        if (squared_norm(direction) <
            tolerance * tolerance) {

            return {
                parameters,
                value,
                iteration,
                true
            };
        }

        for (std::size_t i = 0;
             i < parameters.size();
             ++i) {

            parameters[i] -=
                learning_rate * direction[i];
        }

        const double next =
            objective(parameters);

        if (std::abs(next - value) < tolerance) {
            return {
                parameters,
                next,
                iteration + 1,
                true
            };
        }

        value = next;
    }

    return {
        parameters,
        value,
        max_iterations,
        false
    };
}

OptimizationResult momentum_descent(
    Objective objective,
    Gradient gradient,
    std::vector<double> parameters,
    double learning_rate,
    double momentum,
    std::size_t max_iterations,
    double tolerance) {

    if (learning_rate <= 0.0) {
        throw std::invalid_argument(
            "learning rate must be positive"
        );
    }

    if (momentum < 0.0 || momentum >= 1.0) {
        throw std::invalid_argument(
            "momentum must be in [0, 1)"
        );
    }

    std::vector<double> velocity(
        parameters.size(),
        0.0
    );

    double value = objective(parameters);

    for (std::size_t iteration = 0;
         iteration < max_iterations;
         ++iteration) {

        const auto direction =
            gradient(parameters);

        if (direction.size() !=
            parameters.size()) {

            throw std::invalid_argument(
                "gradient dimension mismatch"
            );
        }

        for (std::size_t i = 0;
             i < parameters.size();
             ++i) {

            velocity[i] =
                momentum * velocity[i] +
                learning_rate * direction[i];

            parameters[i] -= velocity[i];
        }

        const double next =
            objective(parameters);

        if (std::abs(next - value) < tolerance) {
            return {
                parameters,
                next,
                iteration + 1,
                true
            };
        }

        value = next;
    }

    return {
        parameters,
        value,
        max_iterations,
        false
    };
}

}
