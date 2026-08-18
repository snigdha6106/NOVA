#include "novacompute/linalg/matrix.hpp"
#include "novacompute/graph/graph.hpp"
#include "novacompute/graph/shortest_path.hpp"
#include "novacompute/crypto/sha256.hpp"

#include <chrono>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace NovaCompute;

template <typename Function>
void benchmark(
    const std::string& name,
    Function function,
    std::size_t iterations) {

    const auto start =
        std::chrono::steady_clock::now();

    for (std::size_t i = 0;
         i < iterations;
         ++i) {

        function(i);
    }

    const auto end =
        std::chrono::steady_clock::now();

    const auto duration =
        std::chrono::duration_cast<
            std::chrono::microseconds
        >(end - start);

    std::cout
        << name
        << ": "
        << duration.count()
        << " us"
        << std::endl;
}

int main() {

    benchmark(
        "SHA256",
        [](std::size_t i) {

            crypto::SHA256 hash;

            hash.update(
                "NovaCompute benchmark input " +
                std::to_string(i)
            );

            volatile auto result =
                hash.hex_digest();

            (void)result;
        },
        1000
    );

    benchmark(
        "Matrix multiplication",
        [](std::size_t) {

            linalg::Matrix a(32, 32, 1.5);
            linalg::Matrix b(32, 32, 2.5);

            volatile auto result = a * b;

            (void)result;
        },
        100
    );

    graph::Graph graph(1000);

    for (std::size_t i = 0;
         i + 1 < graph.vertices();
         ++i) {

        graph.add_undirected_edge(
            i,
            i + 1,
            1.0
        );
    }

    benchmark(
        "Dijkstra",
        [&](std::size_t) {

            volatile auto result =
                graph::dijkstra(graph, 0);

            (void)result;
        },
        50
    );

    return 0;
}
