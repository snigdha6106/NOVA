#include "novacompute/linalg/matrix.hpp"
#include "novacompute/linalg/vector.hpp"
#include "novacompute/graph/graph.hpp"
#include "novacompute/graph/shortest_path.hpp"
#include "novacompute/crypto/sha256.hpp"
#include "novacompute/optimization/adam.hpp"

#include <iostream>

int main() {

    using namespace NovaCompute;

    linalg::Matrix matrix{
        {4.0, 1.0},
        {2.0, 3.0}
    };

    std::cout
        << "Matrix determinant: "
        << matrix.determinant()
        << std::endl;

    graph::Graph graph(5);

    graph.add_undirected_edge(0, 1, 2.0);
    graph.add_undirected_edge(1, 2, 1.0);
    graph.add_undirected_edge(2, 3, 3.0);
    graph.add_undirected_edge(3, 4, 1.0);

    const auto result =
        graph::dijkstra(graph, 0);

    std::cout
        << "Distance to vertex 4: "
        << result.distance[4]
        << std::endl;

    crypto::SHA256 hash;

    hash.update("NovaCompute");

    std::cout
        << "SHA256: "
        << hash.hex_digest()
        << std::endl;

    optimization::Objective objective =
        [](const std::vector<double>& x) {

            double result = 0.0;

            for (double value : x) {
                result += value * value;
            }

            return result;
        };

    optimization::Gradient gradient =
        [](const std::vector<double>& x) {

            std::vector<double> result(x.size());

            for (std::size_t i = 0;
                 i < x.size();
                 ++i) {

                result[i] = 2.0 * x[i];
            }

            return result;
        };

    const auto optimized =
        optimization::adam(
            objective,
            gradient,
            {5.0, -3.0, 2.0},
            0.05,
            0.9,
            0.999,
            1e-8,
            1000
        );

    std::cout
        << "Optimization objective: "
        << optimized.objective
        << std::endl;

    return 0;
}
