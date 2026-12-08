#ifndef ALGORITHM_LIB_GRAPH_BASIC_GRAPH_HPP
#define ALGORITHM_LIB_GRAPH_BASIC_GRAPH_HPP 1

#include "common.hpp"
#include <cassert>
#include <deque>
#include <iostream>
#include <numeric>
#include <queue>
#include <stdexcept>

namespace graph {

template <class G>
class RootedTree;

// Directed: directed edges; Cost=void: unweighted; IsTree: undirected tree.
template <bool Directed = false, class Cost = void, bool IsTree = false>
class BasicGraph {
    static_assert(!Directed || !IsTree, "IsTree denotes an undirected tree");

  public:
    static constexpr bool directed = Directed, weighted = !std::is_void_v<Cost>, is_tree_type = IsTree;
    using cost_type = std::conditional_t<weighted, Cost, int>;
    using distance_type = std::common_type_t<cost_type, long long>;
    static_assert(std::is_arithmetic_v<cost_type> && !std::is_same_v<cost_type, bool>);
    struct Edge {
        int from, to;
        cost_type cost;
        int id;
    };

  private:
    int n_, input_m_;
    bool zero_based_ = false;
    std::vector<std::vector<Edge>> adj_;
    std::vector<Edge> edges_;
    void check_vertex(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("graph vertex");
    }
    static int checked_n(int n) {
        if (n < 0 || (IsTree && n == 0)) throw std::invalid_argument("graph size");
        return n;
    }
    void insert(int u, int v, cost_type w) {
        check_vertex(u);
        check_vertex(v);
        int id = m();
        edges_.push_back({u, v, w, id});
        adj_[u].push_back({u, v, w, id});
        if constexpr (!Directed) adj_[v].push_back({v, u, w, id});
    }

  public:
    explicit BasicGraph(int n = IsTree ? 1 : 0)
        : n_(checked_n(n)), input_m_(IsTree ? n_ - 1 : 0), adj_(n_) {
    }
    BasicGraph(int n, int m) : BasicGraph(n) {
        if (m < 0 || (IsTree && m != n_ - 1)) throw std::invalid_argument("graph edge count");
        input_m_ = m;
        edges_.reserve(m);
    }
    BasicGraph(int n, zero_based_t) : BasicGraph(n) {
        zero_based_ = true;
    }
    BasicGraph(int n, int m, zero_based_t) : BasicGraph(n, m) {
        zero_based_ = true;
    }
    BasicGraph(int n, const std::vector<std::pair<int, int>>& es)
        requires(!weighted)
        : BasicGraph(n, int(es.size())) {
        for (auto [u, v] : es) add_edge(u, v);
        if constexpr (IsTree) validate_tree();
    }
    BasicGraph(int n, const std::vector<std::tuple<int, int, cost_type>>& es)
        requires weighted
        : BasicGraph(n, int(es.size())) {
        for (auto [u, v, w] : es) add_edge(u, v, w);
        if constexpr (IsTree) validate_tree();
    }
    int n() const noexcept {
        return n_;
    }
    int m() const noexcept {
        return int(edges_.size());
    }
    const auto& edges() const noexcept {
        return edges_;
    }
    const auto& edge(int id) const {
        return edges_.at(id);
    }
    const auto& operator[](int v) const {
        return adj_.at(v);
    }
    int degree(int v) const {
        return int(adj_.at(v).size());
    }
    int add_edge(int u, int v)
        requires(!weighted)
    {
        insert(u, v, 1);
        return m() - 1;
    }
    int add_edge(int u, int v, cost_type w = 1)
        requires weighted
    {
        insert(u, v, w);
        return m() - 1;
    }
    friend std::istream& operator>>(std::istream& is, BasicGraph& g) {
        BasicGraph tmp(g.n_, g.input_m_);
        tmp.zero_based_ = g.zero_based_;
        for (int i = 0; i < g.input_m_; ++i) {
            int u, v;
            cost_type w = 1;
            if (!(is >> u >> v)) return is;
            if constexpr (weighted)
                if (!(is >> w)) return is;
            if (!g.zero_based_) {
                if (u <= 0 || v <= 0) {
                    is.setstate(std::ios::failbit);
                    return is;
                }
                --u;
                --v;
            }
            if (u < 0 || u >= g.n_ || v < 0 || v >= g.n_) {
                is.setstate(std::ios::failbit);
                return is;
            }
            tmp.insert(u, v, w);
        }
        if constexpr (IsTree)
            if (!tmp.is_tree()) {
                is.setstate(std::ios::failbit);
                return is;
            }
        g = std::move(tmp);
        return is;
    }

  private:
    // Mode 0: BFS, 1: 0-1 BFS, 2: Dijkstra.
    template <int Mode, class... O>
    auto shortest(const std::vector<int>& sources, O... options) const {
        Options opt(std::move(options)...);
        using W = std::conditional_t<Mode == 0, int,
                                     std::decay_t<decltype(opt.template invoke<edge_cost_tag>(StoredCost{}, std::declval<const Edge&>()))>>;
        using D = std::conditional_t<Mode == 0, int, std::common_type_t<W, long long>>;
        ShortestPathResult<D> r(n_);
        using Item = std::pair<D, int>;
        std::deque<Item> q;
        std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
        auto push = [&](D d, int v, D w) {
            if constexpr (Mode == 2)
                pq.emplace(d, v);
            else if constexpr (Mode == 1) {
                if (w == 0)
                    q.emplace_front(d, v);
                else
                    q.emplace_back(d, v);
            } else
                q.emplace_back(d, v);
        };
        for (int s : sources) {
            check_vertex(s);
            if (r.dist[s] == 0) continue;
            r.dist[s] = 0;
            push(0, s, 1);
            opt.template invoke<on_discover_tag>(Noop{}, s, D(0));
        }
        auto empty = [&] {
            if constexpr (Mode == 2)
                return pq.empty();
            else
                return q.empty();
        };
        while (!empty()) {
            Item item;
            if constexpr (Mode == 2) {
                item = pq.top();
                pq.pop();
            } else {
                item = q.front();
                q.pop_front();
            }
            auto [d, u] = item;
            if (r.settled[u] || r.dist[u] != d) continue;
            r.settled[u] = 1;
            opt.template invoke<on_settle_tag>(Noop{}, u, d);
            if (opt.template invoke<stop_tag>(NeverStop{}, u, d)) {
                r.complete = false;
                break;
            }
            for (const auto& e : adj_[u]) {
                if (!opt.template invoke<allow_edge_tag>(AllowAll{}, e)) continue;
                opt.template invoke<on_edge_tag>(Noop{}, e);
                D w = 1;
                if constexpr (Mode != 0) w = opt.template invoke<edge_cost_tag>(StoredCost{}, e);
                if (!(w >= 0) || (Mode == 1 && w != 0 && w != 1))
                    throw std::domain_error("invalid shortest-path edge cost");
                // Representable finite distances must be strictly below inf.
                if (w >= r.inf || d >= r.inf - w) throw std::overflow_error("shortest path distance");
                D next = d + w, old = r.dist[e.to];
                if (next < old) {
                    r.dist[e.to] = next;
                    r.parent[e.to] = u;
                    r.parent_edge[e.to] = e.id;
                    if (old == r.inf) opt.template invoke<on_discover_tag>(Noop{}, e.to, next);
                    opt.template invoke<on_relax_tag>(Noop{}, e, old, next);
                    push(next, e.to, w);
                } else if (next == old)
                    opt.template invoke<on_tie_tag>(Noop{}, e, next);
            }
            opt.template invoke<on_finish_tag>(Noop{}, u);
        }
        return r;
    }

  public:
    template <class... O>
    auto bfs(int s, O... o) const {
        return shortest<0>({s}, std::move(o)...);
    }
    template <class... O>
    auto bfs(const std::vector<int>& s, O... o) const {
        return shortest<0>(s, std::move(o)...);
    }
    template <class... O>
    auto zero_one_bfs(int s, O... o) const {
        return shortest<1>({s}, std::move(o)...);
    }
    template <class... O>
    auto zero_one_bfs(const std::vector<int>& s, O... o) const {
        return shortest<1>(s, std::move(o)...);
    }
    template <class... O>
    auto dijkstra(int s, O... o) const {
        return shortest<2>({s}, std::move(o)...);
    }
    template <class... O>
    auto dijkstra(const std::vector<int>& s, O... o) const {
        return shortest<2>(s, std::move(o)...);
    }

  private:
    template <class... O>
    DFSResult dfs_impl(int start, O... options) const {
        Options opt(std::move(options)...);
        DFSResult r;
        r.parent.assign(n_, -1);
        r.parent_edge.assign(n_, -1);
        r.depth.assign(n_, -1);
        std::vector<unsigned char> color(n_, 0);
        struct Frame {
            int v;
            std::size_t i;
        };
        std::vector<Frame> stack;
        auto enter = [&](int v, int p) {
            color[v] = 1;
            r.parent[v] = p;
            r.depth[v] = p == -1 ? 0 : r.depth[p] + 1;
            r.preorder.push_back(v);
            stack.push_back({v, 0});
            opt.template invoke<on_enter_tag>(Noop{}, v, p);
        };
        for (int k = 0; k < (start == -1 ? n_ : 1); ++k) {
            int s = start == -1 ? k : start;
            if (color[s]) continue;
            enter(s, -1);
            while (!stack.empty()) {
                int u = stack.back().v;
                if (opt.template invoke<stop_tag>(NeverStop{}, u, r.depth[u])) {
                    r.complete = false;
                    return r;
                }
                if (stack.back().i == adj_[u].size()) {
                    opt.template invoke<on_exit_tag>(Noop{}, u, r.parent[u]);
                    r.postorder.push_back(u);
                    color[u] = 2;
                    stack.pop_back();
                    if (!stack.empty()) {
                        int p = stack.back().v;
                        // Parent frame advanced past the tree edge before descending.
                        opt.template invoke<on_return_tag>(Noop{}, adj_[p][stack.back().i - 1]);
                    }
                    continue;
                }
                const auto& e = adj_[u][stack.back().i++];
                if (!opt.template invoke<allow_edge_tag>(AllowAll{}, e)) continue;
                opt.template invoke<on_edge_tag>(Noop{}, e);
                if constexpr (!Directed)
                    if (e.id == r.parent_edge[u]) continue;
                if (color[e.to] == 0) {
                    opt.template invoke<on_tree_edge_tag>(Noop{}, e);
                    r.parent_edge[e.to] = e.id;
                    enter(e.to, u);
                } else if (color[e.to] == 1)
                    opt.template invoke<on_back_edge_tag>(Noop{}, e);
            }
        }
        return r;
    }

  public:
    template <class... O>
    DFSResult dfs(int s, O... o) const {
        check_vertex(s);
        return dfs_impl(s, std::move(o)...);
    }
    template <class... O>
    DFSResult dfs_all(O... o) const {
        return dfs_impl(-1, std::move(o)...);
    }

    template <class... O>
    auto bellman_ford(int s, O... options) const {
        check_vertex(s);
        Options opt(std::move(options)...);
        using W = std::decay_t<decltype(opt.template invoke<edge_cost_tag>(StoredCost{}, std::declval<const Edge&>()))>;
        using D = std::common_type_t<W, long long>;
        BellmanFordResult<D> r(n_);
        r.dist[s] = 0;
        // Finite distances and candidate additions must fit D and differ from inf.
        for (int pass = 0; pass < n_ - 1; ++pass) {
            bool changed = false;
            for (int u = 0; u < n_; ++u)
                if (r.dist[u] != r.inf)
                    for (const auto& e : adj_[u]) {
                        if (!opt.template invoke<allow_edge_tag>(AllowAll{}, e)) continue;
                        D nd = r.dist[u] + D(opt.template invoke<edge_cost_tag>(StoredCost{}, e));
                        if (nd < r.dist[e.to]) {
                            D old = r.dist[e.to];
                            r.dist[e.to] = nd;
                            r.parent[e.to] = u;
                            r.parent_edge[e.to] = e.id;
                            changed = true;
                            opt.template invoke<on_relax_tag>(Noop{}, e, old, nd);
                        }
                    }
            if (!changed) break;
        }
        std::queue<int> q;
        for (int u = 0; u < n_; ++u)
            if (r.dist[u] != r.inf)
                for (const auto& e : adj_[u])
                    if (opt.template invoke<allow_edge_tag>(AllowAll{}, e) && r.dist[u] + D(opt.template invoke<edge_cost_tag>(StoredCost{}, e)) < r.dist[e.to] && !r.negative[e.to]) {
                        r.negative[e.to] = 1;
                        q.push(e.to);
                    }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto& e : adj_[u])
                if (!r.negative[e.to] && opt.template invoke<allow_edge_tag>(AllowAll{}, e)) {
                    r.negative[e.to] = 1;
                    q.push(e.to);
                }
        }
        for (int v = 0; v < n_; ++v) r.settled[v] = r.dist[v] != r.inf && !r.negative[v];
        return r;
    }
    auto floyd_warshall() const {
        using D = distance_type;
        constexpr D inf = ShortestPathResult<D>::inf;
        std::vector d(n_, std::vector<D>(n_, inf));
        for (int i = 0; i < n_; ++i) d[i][i] = 0;
        for (int u = 0; u < n_; ++u)
            for (const auto& e : adj_[u]) d[u][e.to] = std::min(d[u][e.to], D(e.cost));
        for (int k = 0; k < n_; ++k)
            for (int i = 0; i < n_; ++i)
                if (d[i][k] != inf)
                    for (int j = 0; j < n_; ++j)
                        if (d[k][j] != inf)
                            d[i][j] = std::min(d[i][j], D(d[i][k] + d[k][j]));
        return d;
    }
    auto reversed() const
        requires Directed
    {
        BasicGraph g(n_);
        for (const auto& e : edges_) g.insert(e.to, e.from, e.cost);
        return g;
    }
    std::vector<std::vector<int>> connected_components() const
        requires(!Directed)
    {
        auto r = dfs_all();
        std::vector<std::vector<int>> groups;
        for (int v : r.preorder) {
            if (r.parent[v] == -1) groups.emplace_back();
            groups.back().push_back(v);
        }
        return groups;
    }
    bool is_tree() const
        requires(!Directed)
    {
        return n_ > 0 && m() == n_ - 1 && int(dfs(0).preorder.size()) == n_;
    }
    void validate_tree() const
        requires(!Directed)
    {
        if (!is_tree()) throw std::invalid_argument("expected a connected acyclic graph");
    }
    bool is_bipartite() const
        requires(!Directed)
    {
        std::vector<int> color(n_, -1);
        for (int s = 0; s < n_; ++s)
            if (color[s] == -1) {
                std::queue<int> q;
                q.push(s);
                color[s] = 0;
                while (!q.empty()) {
                    int u = q.front();
                    q.pop();
                    for (const auto& e : adj_[u]) {
                        if (color[e.to] == color[u]) return false;
                        if (color[e.to] == -1) {
                            color[e.to] = 1 - color[u];
                            q.push(e.to);
                        }
                    }
                }
            }
        return true;
    }
    std::optional<TrailResult> find_cycle() const {
        std::vector<int> p(n_, -1), pe(n_, -1);
        std::optional<TrailResult> res;
        dfs_all(graph::on_tree_edge([&](const Edge& e) {
                    p[e.to] = e.from;
                    pe[e.to] = e.id;
                }),
                graph::on_back_edge([&](const Edge& e) {
                    if (res) return;
                    TrailResult t;
                    for (int v = e.from; v != e.to; v = p[v]) {
                        t.vertices.push_back(v);
                        t.edge_ids.push_back(pe[v]);
                    }
                    t.vertices.push_back(e.to);
                    std::reverse(t.vertices.begin(), t.vertices.end());
                    std::reverse(t.edge_ids.begin(), t.edge_ids.end());
                    t.vertices.push_back(e.to);
                    t.edge_ids.push_back(e.id);
                    res = std::move(t);
                }),
                graph::stop([&](int, int) {
                    return bool(res);
                }));
        return res;
    }
    SCCResult scc() const
        requires Directed
    {
        auto order = dfs_all().postorder;
        auto rev = reversed();
        SCCResult r;
        r.id.assign(n_, -1);
        for (auto it = order.rbegin(); it != order.rend(); ++it)
            if (r.id[*it] == -1) {
                int id = int(r.groups.size());
                r.groups.emplace_back();
                std::vector<int> st{*it};
                r.id[*it] = id;
                while (!st.empty()) {
                    int v = st.back();
                    st.pop_back();
                    r.groups.back().push_back(v);
                    for (const auto& e : rev[v])
                        if (r.id[e.to] == -1) {
                            r.id[e.to] = id;
                            st.push_back(e.to);
                        }
                }
            }
        return r;
    }
    auto condensation(const SCCResult& s) const
        requires Directed
    {
        BasicGraph<true> g(int(s.groups.size()));
        std::vector<std::pair<int, int>> es;
        for (const auto& e : edges_)
            if (s.id[e.from] != s.id[e.to]) es.emplace_back(s.id[e.from], s.id[e.to]);
        std::sort(es.begin(), es.end());
        es.erase(std::unique(es.begin(), es.end()), es.end());
        for (auto [u, v] : es) g.add_edge(u, v);
        return g;
    }
    std::optional<std::vector<int>> topological_sort() const
        requires Directed
    {
        std::vector<int> indeg(n_, 0), order;
        for (const auto& e : edges_) ++indeg[e.to];
        std::queue<int> q;
        for (int v = 0; v < n_; ++v)
            if (!indeg[v]) q.push(v);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            order.push_back(v);
            for (const auto& e : adj_[v])
                if (--indeg[e.to] == 0) q.push(e.to);
        }
        if (int(order.size()) != n_) return std::nullopt;
        return order;
    }
    template <class... O>
    auto dag_shortest_path(int s, O... options) const
        requires Directed
    {
        check_vertex(s);
        Options opt(std::move(options)...);
        using W = std::decay_t<decltype(opt.template invoke<edge_cost_tag>(StoredCost{}, std::declval<const Edge&>()))>;
        using D = std::common_type_t<W, long long>;
        auto ord = topological_sort();
        if (!ord) throw std::domain_error("expected DAG");
        ShortestPathResult<D> r(n_);
        r.dist[s] = 0;
        for (int u : *ord)
            if (r.dist[u] != r.inf) {
                r.settled[u] = 1;
                for (const auto& e : adj_[u])
                    if (opt.template invoke<allow_edge_tag>(AllowAll{}, e)) {
                        D nd = r.dist[u] + D(opt.template invoke<edge_cost_tag>(StoredCost{}, e));
                        if (nd < r.dist[e.to]) {
                            D old = r.dist[e.to];
                            r.dist[e.to] = nd;
                            r.parent[e.to] = u;
                            r.parent_edge[e.to] = e.id;
                            opt.template invoke<on_relax_tag>(Noop{}, e, old, nd);
                        }
                    }
            }
        return r;
    }
    LowLinkResult lowlink() const
        requires(!Directed)
    {
        LowLinkResult r;
        r.ord.assign(n_, -1);
        r.low.assign(n_, -1);
        std::vector<int> parent(n_, -1), children(n_, 0);
        std::vector<unsigned char> cut(n_, 0);
        int timer = 0;
        dfs_all(graph::on_enter([&](int v, int p) {
                    parent[v] = p;
                    r.ord[v] = r.low[v] = timer++;
                }),
                graph::on_tree_edge([&](const Edge& e) {
                    ++children[e.from];
                }),
                graph::on_back_edge([&](const Edge& e) {
                    r.low[e.from] = std::min(r.low[e.from], r.ord[e.to]);
                }),
                graph::on_return([&](const Edge& e) {
                    int u = e.from, v = e.to;
                    r.low[u] = std::min(r.low[u], r.low[v]);
                    if (r.ord[u] < r.low[v]) r.bridges.push_back(e.id);
                    if (parent[u] != -1 && r.ord[u] <= r.low[v]) cut[u] = 1;
                }),
                graph::on_exit([&](int v, int p) {
                    if (p == -1 && children[v] >= 2) cut[v] = 1;
                }));
        for (int v = 0; v < n_; ++v)
            if (cut[v]) r.articulation_points.push_back(v);
        std::sort(r.bridges.begin(), r.bridges.end());
        return r;
    }
    // Vertex-biconnected blocks; isolated vertices and self-loops form singleton blocks.
    BiconnectedResult biconnected_components() const
        requires(!Directed)
    {
        BiconnectedResult r;
        std::vector<int> ord(n_, -1), low(n_, -1), stack;
        std::vector<unsigned char> seen(m(), 0);
        int timer = 0;
        auto emit = [&](int last) {
            std::vector<int> ids, vs;
            while (!stack.empty()) {
                int id = stack.back();
                stack.pop_back();
                ids.push_back(id);
                vs.push_back(edges_[id].from);
                vs.push_back(edges_[id].to);
                if (id == last) break;
            }
            std::sort(vs.begin(), vs.end());
            vs.erase(std::unique(vs.begin(), vs.end()), vs.end());
            r.vertices.push_back(std::move(vs));
            r.edge_ids.push_back(std::move(ids));
        };
        dfs_all(graph::on_enter([&](int v, int) {
                    ord[v] = low[v] = timer++;
                }),
                graph::on_tree_edge([&](const Edge& e) {
                    seen[e.id] = 1;
                    stack.push_back(e.id);
                }),
                graph::on_back_edge([&](const Edge& e) {
                    if (seen[e.id]) return;
                    seen[e.id] = 1;
                    if (e.from == e.to) {
                        r.vertices.push_back({e.from});
                        r.edge_ids.push_back({e.id});
                        return;
                    }
                    stack.push_back(e.id);
                    low[e.from] = std::min(low[e.from], ord[e.to]);
                }),
                graph::on_return([&](const Edge& e) {
                    low[e.from] = std::min(low[e.from], low[e.to]);
                    if (low[e.to] >= ord[e.from]) emit(e.id);
                }),
                graph::on_exit([&](int v, int) {
                    if (adj_[v].empty()) {
                        r.vertices.push_back({v});
                        r.edge_ids.emplace_back();
                    }
                }));
        return r;
    }
    auto two_edge_connected_components() const
        requires(!Directed)
    {
        auto ll = lowlink();
        std::vector<unsigned char> blocked(m(), 0);
        for (int id : ll.bridges) blocked[id] = 1;
        auto r = dfs_all(graph::allow_edge([&](const Edge& e) {
            return !blocked[e.id];
        }));
        std::vector<std::vector<int>> groups;
        for (int v : r.preorder) {
            if (r.parent[v] == -1) groups.emplace_back();
            groups.back().push_back(v);
        }
        return groups;
    }
    auto kruskal() const
        requires(!Directed)
    {
        MSTResult<distance_type> r;
        r.components = n_;
        std::vector<int> ids(m()), p(n_, -1);
        std::iota(ids.begin(), ids.end(), 0);
        std::stable_sort(ids.begin(), ids.end(), [&](int a, int b) {
            return edges_[a].cost < edges_[b].cost;
        });
        auto leader = [&](int x) {
            while (p[x] >= 0) {
                if (p[p[x]] >= 0) p[x] = p[p[x]];
                x = p[x];
            }
            return x;
        };
        for (int id : ids) {
            const auto& e = edges_[id];
            int a = leader(e.from), b = leader(e.to);
            if (a == b) continue;
            if (p[a] > p[b]) std::swap(a, b);
            p[a] += p[b];
            p[b] = a;
            --r.components;
            r.cost += e.cost;
            r.edge_ids.push_back(id);
        }
        return r;
    }
    std::optional<TrailResult> eulerian_trail(int start = -1) const {
        if (start != -1) check_vertex(start);
        if (n_ == 0) return TrailResult{};
        int required = -1;
        if constexpr (Directed) {
            std::vector<int> diff(n_, 0);
            for (const auto& e : edges_) {
                ++diff[e.from];
                --diff[e.to];
            }
            int pos = 0, neg = 0;
            for (int v = 0; v < n_; ++v) {
                if (diff[v] == 1) {
                    ++pos;
                    required = v;
                } else if (diff[v] == -1)
                    ++neg;
                else if (diff[v] != 0)
                    return std::nullopt;
            }
            if (pos != neg || pos > 1) return std::nullopt;
            if (required != -1 && start != -1 && start != required) return std::nullopt;
        } else {
            std::vector<int> odd;
            for (int v = 0; v < n_; ++v)
                if (degree(v) % 2) odd.push_back(v);
            if (odd.size() != 0 && odd.size() != 2) return std::nullopt;
            if (odd.size() == 2) {
                required = odd[0];
                if (start != -1 && start != odd[0] && start != odd[1]) return std::nullopt;
            }
        }
        if (start == -1) {
            start = required;
            if (start == -1) {
                start = 0;
                while (start < n_ - 1 && adj_[start].empty()) ++start;
            }
        }
        std::vector<std::size_t> next(n_, 0);
        std::vector<unsigned char> used(m(), 0);
        std::vector<std::pair<int, int>> st{{start, -1}};
        TrailResult r;
        while (!st.empty()) {
            int v = st.back().first;
            auto& i = next[v];
            while (i < adj_[v].size() && used[adj_[v][i].id]) ++i;
            if (i == adj_[v].size()) {
                r.vertices.push_back(v);
                if (st.back().second != -1) r.edge_ids.push_back(st.back().second);
                st.pop_back();
            } else {
                const auto& e = adj_[v][i++];
                used[e.id] = 1;
                st.emplace_back(e.to, e.id);
            }
        }
        if (int(r.edge_ids.size()) != m()) return std::nullopt;
        std::reverse(r.vertices.begin(), r.vertices.end());
        std::reverse(r.edge_ids.begin(), r.edge_ids.end());
        return r;
    }

    RootedTree<BasicGraph> rooted(int root = 0) const
        requires(!Directed);
    auto distance_from(int s) const
        requires IsTree;
    auto diameter() const
        requires IsTree;
    auto centroids() const
        requires IsTree;
    auto centroid_decomposition() const
        requires IsTree;
    template <class... A>
    auto rerooting_dp(A&&... a) const
        requires IsTree;
};

}  // namespace graph

#endif  // ALGORITHM_LIB_GRAPH_BASIC_GRAPH_HPP
