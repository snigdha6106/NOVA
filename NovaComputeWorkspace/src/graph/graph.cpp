#include "novacompute/graph/graph.hpp"

#include <stdexcept>

namespace NovaCompute::graph {

Graph::Graph(std::size_t vertices)
    : adjacency_(vertices) {}

void Graph::add_edge(
    std::size_t from,
    std::size_t to,
    double weight) {

    if (from >= vertices() || to >= vertices()) {
        throw std::out_of_range(
            "graph vertex out of range"
        );
    }

    adjacency_[from].push_back({to, weight});
}

void Graph::add_undirected_edge(
    std::size_t a,
    std::size_t b,
    double weight) {

    add_edge(a, b, weight);
    add_edge(b, a, weight);
}

std::size_t Graph::vertices() const noexcept {
    return adjacency_.size();
}

const std::vector<Edge>& Graph::neighbors(
    std::size_t vertex) const {

    if (vertex >= vertices()) {
        throw std::out_of_range(
            "graph vertex out of range"
        );
    }

    return adjacency_[vertex];
}

}
