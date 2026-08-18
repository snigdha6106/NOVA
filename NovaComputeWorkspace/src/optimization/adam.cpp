#include "novacompute/optimization/adam.hpp"

#include <cmath>
#include <stdexcept>

namespace NovaCompute::optimization {

OptimizationResult adam(
    Objective objective,
    Gradient gradient,
    std::vector<double> parameters,
    double learning_rate,
    double beta1,
    double beta2,
    double epsilon,
    std::size_t max_iterations,
    double tolerance) {

    if (learning_rate <= 0.0) {
        throw std::invalid_argument(
            "learning rate must be positive"
        );
    }

    std::vector<double> first(
        parameters.size(),
        0.0
    );

    std::vector<double> second(
        parameters.size(),
        0.0
    );

    double value = objective(parameters);

    for (std::size_t iteration = 1;
         iteration <= max_iterations;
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

            first[i] =
                beta1 * first[i] +
                (1.0 - beta1) * direction[i];

            second[i] =
                beta2 * second[i] +
                (1.0 - beta2) *
                direction[i] *
                direction[i];

            const double corrected_first =
                first[i] /
                (1.0 - std::pow(
                    beta1,
                    static_cast<double>(iteration)
                ));

            const double corrected_second =
                second[i] /
                (1.0 - std::pow(
                    beta2,
                    static_cast<double>(iteration)
                ));

            parameters[i] -=
                learning_rate *
                corrected_first /
                (std::sqrt(corrected_second) +
                 epsilon);
        }

        const double next =
            objective(parameters);

        if (std::abs(next - value) < tolerance) {
            return {
                parameters,
                next,
                iteration,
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
