#pragma once

#include <cstddef>
#include <limits>
#include <vector>

namespace NovaCompute::graph {

struct Edge {
    std::size_t to;
    double weight;
};

class Graph {
public:
    explicit Graph(std::size_t vertices);

    void add_edge(
        std::size_t from,
        std::size_t to,
        double weight = 1.0
    );

    void add_undirected_edge(
        std::size_t a,
        std::size_t b,
        double weight = 1.0
    );

    std::size_t vertices() const noexcept;

    const std::vector<Edge>& neighbors(
        std::size_t vertex) const;

private:
    std::vector<std::vector<Edge>> adjacency_;
};

constexpr double INF =
    std::numeric_limits<double>::infinity();

}
