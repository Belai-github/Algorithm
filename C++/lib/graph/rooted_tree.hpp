#ifndef ALGORITHM_LIB_GRAPH_ROOTED_TREE_HPP
#define ALGORITHM_LIB_GRAPH_ROOTED_TREE_HPP 1

#include "basic_graph.hpp"
#include <span>

namespace graph {

// Owns a snapshot of the source graph. Its vertex/edge numbering is unchanged.
template <class G>
class RootedTree {
  public:
    using Edge = typename G::Edge;
    using D = typename G::distance_type;
    struct ChildDPBase {};
    template <class T>
    struct ChildDP {
        const Edge& edge;  // parent -> child
        const T& value;
    };

  private:
    G g_;
    int root_;
    std::vector<int> parent_, parent_edge_, depth_, size_, heavy_, in_, out_, order_, postorder_, head_, vertex_;
    std::vector<D> dist_;
    std::vector<std::vector<Edge>> children_;
    // LCA and k-th ancestor use HLD; no separate doubling table.
    void check(int v) const {
        if (v < 0 || v >= n()) throw std::out_of_range("tree vertex");
    }
    void build() {
        g_.validate_tree();
        check(root_);
        int N = n();
        parent_.assign(N, -1);
        parent_edge_.assign(N, -1);
        depth_.assign(N, 0);
        dist_.assign(N, D(0));
        size_.assign(N, 1);
        heavy_.assign(N, -1);
        children_.resize(N);
        std::vector<int> st{root_};
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            order_.push_back(v);
            for (const auto& e : g_[v])
                if (e.id != parent_edge_[v]) {
                    parent_[e.to] = v;
                    parent_edge_[e.to] = e.id;
                    depth_[e.to] = depth_[v] + 1;
                    dist_[e.to] = dist_[v] + D(e.cost);
                    children_[v].push_back(e);
                }
            for (auto it = children_[v].rbegin(); it != children_[v].rend(); ++it) st.push_back(it->to);
        }
        for (auto it = order_.rbegin(); it != order_.rend(); ++it) {
            int v = *it;
            for (const auto& e : children_[v]) {
                int c = e.to;
                size_[v] += size_[c];
                if (heavy_[v] == -1 || size_[heavy_[v]] < size_[c]) heavy_[v] = c;
            }
        }
        // A genuine DFS postorder with original adjacency order.
        struct Frame {
            int v;
            std::size_t i;
        };
        std::vector<Frame> frames{{root_, 0}};
        while (!frames.empty()) {
            auto& f = frames.back();
            if (f.i == children_[f.v].size()) {
                postorder_.push_back(f.v);
                frames.pop_back();
            } else {
                int c = children_[f.v][f.i++].to;
                frames.push_back({c, 0});
            }
        }
        // Heavy-first Euler numbering serves both subtree intervals and HLD.
        in_.resize(N);
        out_.resize(N);
        head_.resize(N);
        vertex_.reserve(N);
        std::vector<std::pair<int, int>> pending{{root_, root_}};
        while (!pending.empty()) {
            auto [v, h] = pending.back();
            pending.pop_back();
            for (int u = v; u != -1; u = heavy_[u]) {
                head_[u] = h;
                in_[u] = int(vertex_.size());
                vertex_.push_back(u);
                for (auto it = children_[u].rbegin(); it != children_[u].rend(); ++it)
                    if (it->to != heavy_[u]) pending.emplace_back(it->to, it->to);
            }
        }
        for (int v = 0; v < N; ++v) out_[v] = in_[v] + size_[v];
    }

  public:
    explicit RootedTree(const G& g, int root = 0) : g_(g), root_(root) {
        build();
    }
    int n() const noexcept {
        return g_.n();
    }
    int root() const noexcept {
        return root_;
    }
    const G& graph() const noexcept {
        return g_;
    }
    const auto& children(int v) const {
        return children_.at(v);
    }
    const auto& parents() const noexcept {
        return parent_;
    }
    const auto& parent_edges() const noexcept {
        return parent_edge_;
    }
    const auto& depths() const noexcept {
        return depth_;
    }
    const auto& distances_from_root() const noexcept {
        return dist_;
    }
    const auto& subtree_sizes() const noexcept {
        return size_;
    }
    const auto& preorder() const noexcept {
        return order_;
    }
    const auto& postorder() const noexcept {
        return postorder_;
    }
    const auto& euler_order() const noexcept {
        return vertex_;
    }
    int parent(int v) const {
        return parent_.at(v);
    }
    int parent_edge(int v) const {
        return parent_edge_.at(v);
    }
    int depth(int v) const {
        return depth_.at(v);
    }
    D dist_from_root(int v) const {
        return dist_.at(v);
    }
    int subtree_size(int v) const {
        return size_.at(v);
    }
    int in(int v) const {
        return in_.at(v);
    }
    int out(int v) const {
        return out_.at(v);
    }
    int vertex_at(int i) const {
        return vertex_.at(i);
    }
    std::pair<int, int> subtree_interval(int v) const {
        return {in(v), out(v)};
    }
    bool is_ancestor(int u, int v) const {
        return in(u) <= in(v) && in(v) < out(u);
    }
    int lca(int u, int v) const {
        check(u);
        check(v);
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] < depth_[head_[v]]) std::swap(u, v);
            u = parent_[head_[u]];
        }
        return depth_[u] < depth_[v] ? u : v;
    }
    D dist(int u, int v) const {
        int a = lca(u, v);
        return (dist_[u] - dist_[a]) + (dist_[v] - dist_[a]);
    }
    int edge_distance(int u, int v) const {
        int a = lca(u, v);
        return (depth_[u] - depth_[a]) + (depth_[v] - depth_[a]);
    }
    int kth_ancestor(int v, long long k) const {
        check(v);
        if (k < 0 || k > depth_[v]) return -1;
        while (k > depth_[v] - depth_[head_[v]]) {
            k -= depth_[v] - depth_[head_[v]] + 1;
            v = parent_[head_[v]];
        }
        return vertex_[in_[v] - int(k)];
    }
    int jump(int v, long long k) const {
        return kth_ancestor(v, k);
    }
    int jump(int u, int v, long long k) const {
        int a = lca(u, v), d1 = depth_[u] - depth_[a], d2 = depth_[v] - depth_[a];
        if (k < 0 || k > static_cast<long long>(d1) + d2) return -1;
        return k <= d1 ? kth_ancestor(u, k) : kth_ancestor(v, static_cast<long long>(d1) + d2 - k);
    }
    bool on_path(int u, int v, int x) const {
        return static_cast<long long>(edge_distance(u, x)) + edge_distance(x, v) == edge_distance(u, v);
    }
    std::vector<int> path(int u, int v) const {
        int a = lca(u, v);
        std::vector<int> res, right;
        for (; u != a; u = parent_[u]) res.push_back(u);
        res.push_back(a);
        for (; v != a; v = parent_[v]) right.push_back(v);
        res.insert(res.end(), right.rbegin(), right.rend());
        return res;
    }
    std::vector<int> edge_path(int u, int v) const {
        int a = lca(u, v);
        std::vector<int> res, right;
        for (; u != a; u = parent_[u]) res.push_back(parent_edge_[u]);
        for (; v != a; v = parent_[v]) right.push_back(parent_edge_[v]);
        res.insert(res.end(), right.rbegin(), right.rend());
        return res;
    }
    // Each half-open segment is in u->v traversal order.
    // edge_mode omits the LCA's position (edge values live at child positions).
    std::vector<PathSegment> path_segments(int u, int v, bool edge_mode = false) const {
        check(u);
        check(v);
        std::vector<PathSegment> left, right;
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] >= depth_[head_[v]]) {
                left.push_back({in_[head_[u]], in_[u] + 1, true});
                u = parent_[head_[u]];
            } else {
                right.push_back({in_[head_[v]], in_[v] + 1, false});
                v = parent_[head_[v]];
            }
        }
        if (depth_[u] >= depth_[v]) {
            int l = in_[v] + int(edge_mode), r = in_[u] + 1;
            if (l < r) left.push_back({l, r, true});
        } else {
            int l = in_[u] + int(edge_mode), r = in_[v] + 1;
            if (l < r) left.push_back({l, r, false});
        }
        left.insert(left.end(), right.rbegin(), right.rend());
        return left;
    }
    template <class F>
    void for_each_path(int u, int v, F&& f, bool edge_mode = false) const {
        for (auto [l, r, rev] : path_segments(u, v, edge_mode)) {
            if constexpr (std::is_invocable_v<F&, int, int, bool>)
                std::invoke(f, l, r, rev);
            else
                std::invoke(f, l, r);
        }
    }
    template <class F>
    void for_each_subtree(int v, F&& f, bool edge_mode = false) const {
        auto [l, r] = subtree_interval(v);
        l += int(edge_mode);
        if (l < r) std::invoke(f, l, r);
    }
    VirtualTreeResult<D> virtual_tree(std::vector<int> vs) const {
        VirtualTreeResult<D> res;
        if (vs.empty()) return res;
        for (int v : vs) check(v);
        auto cmp = [&](int a, int b) {
            return in_[a] < in_[b];
        };
        std::sort(vs.begin(), vs.end(), cmp);
        vs.erase(std::unique(vs.begin(), vs.end()), vs.end());
        int k = int(vs.size());
        for (int i = 1; i < k; ++i) vs.push_back(lca(vs[i - 1], vs[i]));
        std::sort(vs.begin(), vs.end(), cmp);
        vs.erase(std::unique(vs.begin(), vs.end()), vs.end());
        res.vertices = vs;
        std::vector<int> st;
        for (int v : vs) {
            while (!st.empty() && !is_ancestor(st.back(), v)) st.pop_back();
            if (!st.empty()) res.edges.push_back({st.back(), v, dist_[v] - dist_[st.back()]});
            st.push_back(v);
        }
        return res;
    }

    // General transition: DP type is explicit for generic lambdas.
    // Child references are valid only during the transition.
    template <class T, class F>
    std::vector<T> bottom_up_dp(F&& transition) const {
        std::vector<std::optional<T>> dp(n());
        for (int v : postorder_) {
            std::vector<ChildDP<T>> cs;
            cs.reserve(children_[v].size());
            for (const auto& e : children_[v]) cs.push_back({e, *dp[e.to]});
            dp[v].emplace(std::invoke(transition, v, std::as_const(cs)));
        }
        std::vector<T> res;
        res.reserve(n());
        for (auto& x : dp) res.push_back(std::move(*x));
        return res;
    }
    // S is the aggregate type; V (vertex state) may differ from S.
    template <class Op, class S, class PutEdge, class PutVertex>
    auto bottom_up_dp(Op op, S e, PutEdge put_edge, PutVertex put_vertex) const {
        using V = std::decay_t<std::invoke_result_t<PutVertex&, S, int>>;
        return bottom_up_dp<V>([&](int v, const auto& cs) {
            S x = e;
            for (const auto& c : cs) {
                Edge up{c.edge.to, c.edge.from, c.edge.cost, c.edge.id};
                x = std::invoke(op, std::move(x), std::invoke(put_edge, c.value, up));
            }
            return std::invoke(put_vertex, std::move(x), v);
        });
    }
    template <class T, class F>
    std::vector<T> top_down_dp(T root_value, F&& transition) const {
        std::vector<std::optional<T>> dp(n());
        dp[root_].emplace(std::move(root_value));
        for (int v : order_)
            for (const auto& e : children_[v])
                dp[e.to].emplace(std::invoke(transition, std::as_const(*dp[v]), e));
        std::vector<T> res;
        res.reserve(n());
        for (auto& x : dp) res.push_back(std::move(*x));
        return res;
    }
    // Associative op, identity e. Noncommutative op is supported in adjacency order.
    // put_edge receives a directed edge describing the direction of propagation.
    template <class Op, class S, class PutEdge, class PutVertex>
    auto rerooting_dp(Op op, S e, PutEdge put_edge, PutVertex put_vertex) const {
        using V = std::decay_t<std::invoke_result_t<PutVertex&, S, int>>;
        std::vector<std::vector<S>> msg(n());
        for (int v = 0; v < n(); ++v) msg[v].assign(g_[v].size(), e);
        std::vector<std::optional<S>> up(n()), down(n());
        std::vector<std::optional<V>> ans(n());
        for (int v : postorder_) {
            S x = e;
            for (std::size_t i = 0; i < g_[v].size(); ++i) {
                const auto& a = g_[v][i];
                if (a.id == parent_edge_[v]) continue;
                msg[v][i] = *up[a.to];
                x = std::invoke(op, std::move(x), S(msg[v][i]));
            }
            if (parent_[v] != -1) {
                const auto& original = g_.edge(parent_edge_[v]);
                Edge a{v, parent_[v], original.cost, original.id};
                up[v].emplace(std::invoke(put_edge, std::invoke(put_vertex, std::move(x), v), a));
            }
        }
        for (int v : order_) {
            int deg = g_.degree(v);
            for (int i = 0; i < deg; ++i)
                if (g_[v][i].id == parent_edge_[v]) msg[v][i] = *down[v];
            std::vector<S> pref(deg + 1, e), suff(deg + 1, e);
            for (int i = 0; i < deg; ++i) pref[i + 1] = std::invoke(op, S(pref[i]), S(msg[v][i]));
            for (int i = deg - 1; i >= 0; --i) suff[i] = std::invoke(op, S(msg[v][i]), S(suff[i + 1]));
            ans[v].emplace(std::invoke(put_vertex, S(pref[deg]), v));
            for (int i = 0; i < deg; ++i) {
                const auto& a = g_[v][i];
                if (a.id == parent_edge_[v]) continue;
                S x = std::invoke(op, S(pref[i]), S(suff[i + 1]));
                down[a.to].emplace(std::invoke(put_edge, std::invoke(put_vertex, std::move(x), v), a));
            }
        }
        std::vector<V> res;
        res.reserve(n());
        for (auto& x : ans) res.push_back(std::move(*x));
        return res;
    }
};

template <bool Dir, class Cost, bool Tree>
RootedTree<BasicGraph<Dir, Cost, Tree>>
BasicGraph<Dir, Cost, Tree>::rooted(int root) const
    requires(!Dir)
{
    return RootedTree<BasicGraph>(*this, root);
}

template <bool Dir, class Cost, bool Tree>
auto BasicGraph<Dir, Cost, Tree>::distance_from(int s) const
    requires Tree
{
    return rooted(s).distances_from_root();  // auto copies the vector before the snapshot is destroyed
}

template <bool Dir, class Cost, bool Tree>
auto BasicGraph<Dir, Cost, Tree>::diameter() const
    requires Tree
{
    // For nonnegative edge weights the two-sweep method is valid.
    for (const auto& e : edges())
        if (!(e.cost >= 0)) throw std::domain_error("diameter requires nonnegative weights");
    auto r = rooted(0);
    auto& d = r.distances_from_root();
    int u = int(std::max_element(d.begin(), d.end()) - d.begin());
    auto s = rooted(u);
    auto& dd = s.distances_from_root();
    int v = int(std::max_element(dd.begin(), dd.end()) - dd.begin());
    return DiameterResult<distance_type>{dd[v], u, v, s.path(u, v), s.edge_path(u, v)};
}
template <bool Dir, class Cost, bool Tree>
auto BasicGraph<Dir, Cost, Tree>::centroids() const
    requires Tree
{
    auto r = rooted();
    std::vector<int> res;
    for (int v = 0; v < n(); ++v) {
        int largest = n() - r.subtree_size(v);
        for (const auto& e : r.children(v)) largest = std::max(largest, r.subtree_size(e.to));
        if (largest <= n() / 2) res.push_back(v);
    }
    return res;
}
template <bool Dir, class Cost, bool Tree>
auto BasicGraph<Dir, Cost, Tree>::centroid_decomposition() const
    requires Tree
{
    validate_tree();
    // result[v] is the parent of v in the centroid tree; root has parent -1.
    std::vector<int> result(n(), -1), p(n()), sz(n());
    std::vector<unsigned char> removed(n(), 0);
    std::vector<std::pair<int, int>> pending{{0, -1}};
    while (!pending.empty()) {
        auto [start, cp] = pending.back();
        pending.pop_back();
        std::vector<int> order{start};
        p[start] = -1;
        for (std::size_t i = 0; i < order.size(); ++i) {
            int v = order[i];
            sz[v] = 1;
            for (const auto& e : (*this)[v])
                if (!removed[e.to] && e.to != p[v]) {
                    p[e.to] = v;
                    order.push_back(e.to);
                }
        }
        int k = int(order.size()), c = -1;
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            int v = *it, largest = k - sz[v];
            for (const auto& e : (*this)[v])
                if (!removed[e.to] && p[e.to] == v)
                    largest = std::max(largest, sz[e.to]);
            if (largest <= k / 2) c = v;
            if (p[v] != -1) sz[p[v]] += sz[v];
        }
        removed[c] = 1;
        result[c] = cp;
        for (const auto& e : (*this)[c])
            if (!removed[e.to]) pending.emplace_back(e.to, c);
    }
    return result;
}
template <bool Dir, class Cost, bool Tree>
template <class... A>
auto BasicGraph<Dir, Cost, Tree>::rerooting_dp(A&&... a) const
    requires Tree
{
    return rooted().rerooting_dp(std::forward<A>(a)...);
}

}  // namespace graph

#endif  // ALGORITHM_LIB_GRAPH_ROOTED_TREE_HPP
