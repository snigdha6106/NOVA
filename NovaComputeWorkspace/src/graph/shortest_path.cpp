#include "novacompute/graph/shortest_path.hpp"

#include <algorithm>
#include <functional>
#include <queue>
#include <stdexcept>

namespace NovaCompute::graph {

ShortestPathResult dijkstra(
    const Graph& graph,
    std::size_t source) {

    if (source >= graph.vertices()) {
        throw std::out_of_range("invalid source");
    }

    ShortestPathResult result{
        std::vector<double>(
            graph.vertices(),
            INF
        ),
        std::vector<std::size_t>(
            graph.vertices(),
            static_cast<std::size_t>(-1)
        )
    };

    using Entry =
        std::pair<double, std::size_t>;

    std::priority_queue<
        Entry,
        std::vector<Entry>,
        std::greater<Entry>
    > queue;

    result.distance[source] = 0.0;
    queue.push({0.0, source});

    while (!queue.empty()) {
        const auto [distance, current] =
            queue.top();

        queue.pop();

        if (distance !=
            result.distance[current]) {

            continue;
        }

        for (const auto& edge :
             graph.neighbors(current)) {

            const double candidate =
                distance + edge.weight;

            if (candidate <
                result.distance[edge.to]) {

                result.distance[edge.to] =
                    candidate;

                result.predecessor[edge.to] =
                    current;

                queue.push({
                    candidate,
                    edge.to
                });
            }
        }
    }

    return result;
}

ShortestPathResult bellman_ford(
    const Graph& graph,
    std::size_t source) {

    if (source >= graph.vertices()) {
        throw std::out_of_range("invalid source");
    }

    ShortestPathResult result{
        std::vector<double>(
            graph.vertices(),
            INF
        ),
        std::vector<std::size_t>(
            graph.vertices(),
            static_cast<std::size_t>(-1)
        )
    };

    result.distance[source] = 0.0;

    for (std::size_t iteration = 0;
         iteration + 1 < graph.vertices();
         ++iteration) {

        bool changed = false;

        for (std::size_t from = 0;
             from < graph.vertices();
             ++from) {

            if (result.distance[from] == INF) {
                continue;
            }

            for (const auto& edge :
                 graph.neighbors(from)) {

                const double candidate =
                    result.distance[from] +
                    edge.weight;

                if (candidate <
                    result.distance[edge.to]) {

                    result.distance[edge.to] =
                        candidate;

                    result.predecessor[edge.to] =
                        from;

                    changed = true;
                }
            }
        }

        if (!changed) {
            break;
        }
    }

    return result;
}

std::vector<std::size_t> reconstruct_path(
    const ShortestPathResult& result,
    std::size_t source,
    std::size_t target) {

    std::vector<std::size_t> path;

    if (target >= result.distance.size()) {
        return path;
    }

    if (result.distance[target] == INF) {
        return path;
    }

    std::size_t current = target;

    while (current != source) {
        path.push_back(current);

        const auto predecessor =
            result.predecessor[current];

        if (predecessor ==
            static_cast<std::size_t>(-1)) {

            path.clear();
            return path;
        }

        current = predecessor;
    }

    path.push_back(source);

    std::reverse(
        path.begin(),
        path.end()
    );

    return path;
}

}
