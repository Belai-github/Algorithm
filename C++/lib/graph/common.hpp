#ifndef ALGORITHM_LIB_GRAPH_COMMON_HPP
#define ALGORITHM_LIB_GRAPH_COMMON_HPP 1

#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

namespace graph {

struct zero_based_t {};
inline constexpr zero_based_t zero_based{};

struct Noop {
    template <class... Args>
    constexpr void operator()(Args&&...) const noexcept {
    }
};
struct AllowAll {
    template <class... Args>
    constexpr bool operator()(Args&&...) const noexcept {
        return true;
    }
};
struct NeverStop {
    template <class... Args>
    constexpr bool operator()(Args&&...) const noexcept {
        return false;
    }
};
struct StoredCost {
    template <class E>
    constexpr auto operator()(const E& e) const {
        return e.cost;
    }
};

template <class Tag, class F>
struct Option {
    using tag = Tag;
    F function;
};

#define GRAPH_CALLBACK(name)                                            \
    struct name##_tag {};                                               \
    template <class F>                                                  \
    auto name(F&& f) {                                                  \
        return Option<name##_tag, std::decay_t<F>>{std::forward<F>(f)}; \
    }
GRAPH_CALLBACK(on_discover)
GRAPH_CALLBACK(on_edge)
GRAPH_CALLBACK(on_finish)
GRAPH_CALLBACK(on_settle)
GRAPH_CALLBACK(on_relax)
GRAPH_CALLBACK(on_tie)
GRAPH_CALLBACK(allow_edge)
GRAPH_CALLBACK(edge_cost)
GRAPH_CALLBACK(stop)
GRAPH_CALLBACK(on_enter)
GRAPH_CALLBACK(on_exit)
GRAPH_CALLBACK(on_tree_edge)
GRAPH_CALLBACK(on_back_edge)
GRAPH_CALLBACK(on_return)
#undef GRAPH_CALLBACK

template <class... O>
class Options {
    std::tuple<O...> data;
    template <class Tag, std::size_t I, class Default>
    decltype(auto) select(Default& fallback) {
        if constexpr (I == sizeof...(O))
            return (fallback);
        else if constexpr (std::is_same_v<Tag, typename std::tuple_element_t<I, std::tuple<O...>>::tag>)
            return (std::get<I>(data).function);
        else
            return select<Tag, I + 1>(fallback);
    }

  public:
    explicit Options(O... options) : data(std::move(options)...) {
    }
    template <class Tag, class Default, class... A>
    decltype(auto) invoke(Default fallback, A&&... args) {
        static_assert((0 + ... + int(std::is_same_v<Tag, typename O::tag>)) <= 1,
                      "duplicate graph callback");
        return std::invoke(select<Tag, 0>(fallback), std::forward<A>(args)...);
    }
};

template <class D>
struct ShortestPathResult {
    static constexpr D inf = std::numeric_limits<D>::max();
    std::vector<D> dist;
    std::vector<int> parent, parent_edge;
    std::vector<unsigned char> settled;
    bool complete = true;

    explicit ShortestPathResult(int n)
        : dist(n, inf), parent(n, -1), parent_edge(n, -1), settled(n, 0) {
    }
    D operator[](int v) const {
        return dist.at(v);
    }
    bool reachable(int v) const {
        return settled.at(v) && dist.at(v) != inf;
    }
    std::vector<int> path(int v) const {
        if (!reachable(v)) return {};
        std::vector<int> res;
        for (; v != -1; v = parent[v]) res.push_back(v);
        std::reverse(res.begin(), res.end());
        return res;
    }
    std::vector<int> edge_path(int v) const {
        if (!reachable(v)) return {};
        std::vector<int> res;
        for (; parent[v] != -1; v = parent[v]) res.push_back(parent_edge[v]);
        std::reverse(res.begin(), res.end());
        return res;
    }
};

template <class D>
struct BellmanFordResult : ShortestPathResult<D> {
    std::vector<unsigned char> negative;
    explicit BellmanFordResult(int n) : ShortestPathResult<D>(n), negative(n, 0) {
    }
    bool reachable(int v) const {
        return this->dist.at(v) != this->inf;
    }
    bool finite(int v) const {
        return reachable(v) && !negative.at(v);
    }
    bool has_negative_cycle() const {
        return std::find(negative.begin(), negative.end(), 1) != negative.end();
    }
    std::vector<int> path(int v) const {
        return finite(v) ? ShortestPathResult<D>::path(v) : std::vector<int>{};
    }
    std::vector<int> edge_path(int v) const {
        return finite(v) ? ShortestPathResult<D>::edge_path(v) : std::vector<int>{};
    }
};

struct DFSResult {
    std::vector<int> parent, parent_edge, preorder, postorder, depth;
    bool complete = true;
};
struct SCCResult {
    std::vector<int> id;
    std::vector<std::vector<int>> groups;
};
struct LowLinkResult {
    std::vector<int> ord, low, bridges, articulation_points;
};
struct BiconnectedResult {
    std::vector<std::vector<int>> vertices, edge_ids;
};
struct TrailResult {
    std::vector<int> vertices, edge_ids;
};
template <class D>
struct MSTResult {
    D cost{};
    std::vector<int> edge_ids;
    int components = 0;
    bool connected() const {
        return components <= 1;
    }
};
template <class D>
struct DiameterResult {
    D length{};
    int u = -1, v = -1;
    std::vector<int> path, edge_ids;
};
struct PathSegment {
    int l, r;
    bool rev;
};
template <class D>
struct VirtualTreeResult {
    struct Edge {
        int from, to;
        D cost;
    };
    std::vector<int> vertices;  // 元の頂点番号。先頭は根
    std::vector<Edge> edges;    // 元の頂点番号で親から子へ
};

}  // namespace graph

#endif  // ALGORITHM_LIB_GRAPH_COMMON_HPP
