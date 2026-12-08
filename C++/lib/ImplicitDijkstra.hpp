#ifndef ALGORITHM_LIB_IMPLICITDIJKSTRA_HPP
#define ALGORITHM_LIB_IMPLICITDIJKSTRA_HPP 1

// ――――――――――――――――――――――――――――――――
//  Implicit Dijkstra Sequence
// ――――――――――――――――――――――――――――――――
template <typename T, bool UNIQUE_PATH = false, typename State, typename F>
vector<pair<T, State>> ImplicitDijkstraSequence(State start, F expand, int limit = -1) {
    using P = pair<T, State>;
    priority_queue<P, vector<P>, greater<P>> pq;
    map<State, T> dist;
    vector<pair<T, State>> result;

    if (limit > 0) result.reserve(limit);

    pq.push({0, start});
    if constexpr (!UNIQUE_PATH) dist[start] = 0;

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if constexpr (!UNIQUE_PATH) {
            if (dist.count(u) && dist[u] < d) continue;
        }

        result.push_back({d, u});
        if (limit > 0 && (int)result.size() >= limit) break;

        for (auto [v, cost_diff] : expand(u)) {
            T next_cost = d + cost_diff;

            if constexpr (UNIQUE_PATH) {
                pq.push({next_cost, v});
            } else {
                if (!dist.count(v) || dist[v] > next_cost) {
                    dist[v] = next_cost;
                    pq.push({next_cost, v});
                }
            }
        }
    }
    return result;
}

#endif  // ALGORITHM_LIB_IMPLICITDIJKSTRA_HPP
