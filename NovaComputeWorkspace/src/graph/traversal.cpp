#include "novacompute/graph/traversal.hpp"

#include <queue>
#include <stdexcept>

namespace NovaCompute::graph {

std::vector<std::size_t> bfs(
    const Graph& graph,
    std::size_t source) {

    if (source >= graph.vertices()) {
        throw std::out_of_range("invalid source");
    }

    std::vector<bool> visited(graph.vertices(), false);
    std::vector<std::size_t> order;

    std::queue<std::size_t> queue;

    queue.push(source);
    visited[source] = true;

    while (!queue.empty()) {
        const auto current = queue.front();
        queue.pop();

        order.push_back(current);

        for (const auto& edge :
             graph.neighbors(current)) {

            if (!visited[edge.to]) {
                visited[edge.to] = true;
                queue.push(edge.to);
            }
        }
    }

    return order;
}

namespace {

void dfs_visit(
    const Graph& graph,
    std::size_t vertex,
    std::vector<bool>& visited,
    std::vector<std::size_t>& order) {

    visited[vertex] = true;
    order.push_back(vertex);

    for (const auto& edge :
         graph.neighbors(vertex)) {

        if (!visited[edge.to]) {
            dfs_visit(
                graph,
                edge.to,
                visited,
                order
            );
        }
    }
}

}

std::vector<std::size_t> dfs(
    const Graph& graph,
    std::size_t source) {

    if (source >= graph.vertices()) {
        throw std::out_of_range("invalid source");
    }

    std::vector<bool> visited(graph.vertices());
    std::vector<std::size_t> order;

    dfs_visit(
        graph,
        source,
        visited,
        order
    );

    return order;
}

std::vector<std::size_t> connected_components(
    const Graph& graph) {

    std::vector<std::size_t> component(
        graph.vertices(),
        static_cast<std::size_t>(-1)
    );

    std::size_t component_id = 0;

    for (std::size_t start = 0;
         start < graph.vertices();
         ++start) {

        if (component[start] !=
            static_cast<std::size_t>(-1)) {

            continue;
        }

        std::queue<std::size_t> queue;
        queue.push(start);
        component[start] = component_id;

        while (!queue.empty()) {
            const auto current = queue.front();
            queue.pop();

            for (const auto& edge :
                 graph.neighbors(current)) {

                if (component[edge.to] ==
                    static_cast<std::size_t>(-1)) {

                    component[edge.to] =
                        component_id;

                    queue.push(edge.to);
                }
            }
        }

        ++component_id;
    }

    return component;
}

}
