#pragma once

#include "novacompute/graph/graph.hpp"

#include <cstddef>
#include <vector>

namespace NovaCompute::graph {

std::vector<std::size_t> bfs(
    const Graph& graph,
    std::size_t source
);

std::vector<std::size_t> dfs(
    const Graph& graph,
    std::size_t source
);

std::vector<std::size_t> connected_components(
    const Graph& graph
);

}
