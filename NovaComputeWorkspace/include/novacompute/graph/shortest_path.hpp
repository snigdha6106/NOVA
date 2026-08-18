#pragma once

#include "novacompute/graph/graph.hpp"

#include <cstddef>
#include <vector>

namespace NovaCompute::graph {

struct ShortestPathResult {
    std::vector<double> distance;
    std::vector<std::size_t> predecessor;
};

ShortestPathResult dijkstra(
    const Graph& graph,
    std::size_t source
);

ShortestPathResult bellman_ford(
    const Graph& graph,
    std::size_t source
);

std::vector<std::size_t> reconstruct_path(
    const ShortestPathResult& result,
    std::size_t source,
    std::size_t target
);

}
