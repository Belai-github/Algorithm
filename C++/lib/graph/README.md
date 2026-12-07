# Unified graph library (C++20)

`#include "Graph.hpp"` だけで利用できる。ACLへの依存はない。

## グラフ型

```cpp
template<bool Directed = false, class Cost = void, bool IsTree = false>
using BasicGraph = graph::BasicGraph<Directed, Cost, IsTree>;
```

| 型 | 有向性 | 重み | 木 |
|---|---|---|---|
| Graph | 無向 | なし | 任意 |
| DiGraph | 有向 | なし | 任意 |
| WGraph | 無向 | long long | 任意 |
| WDiGraph | 有向 | long long | 任意 |
| Tree | 無向 | なし | 木 |
| WTree | 無向 | long long | 木 |

例えば `BasicGraph<true, double>` は実数重み付き有向グラフ。IsTree は無向木のみ許す。

## 構築・入力

```cpp
Graph G(N, M);
cin >> G;                  // M 行の u v
WGraph H(N, M);
cin >> H;                  // M 行の u v w
Tree T(N);
cin >> T;                  // N-1 行の u v

DiGraph D(N);
D.add_edge(0, 1);

Graph Z(N, M, graph::zero_based);
cin >> Z;
```

ストリーム入力は既定で1-indexed。その他のAPIは0-indexed。
`Graph(N, edges)`（pairのvector）、`WGraph(N, edges)`（tupleのvector）による構築も可能。
入力失敗時は failbit を設定して元のグラフを保持する。入力は既存の辺を置換する。
`m()` は実際の登録辺数、`n()` は頂点数。`Graph(N)` の予定入力辺数は0。

`G[v]` は読み取り専用の隣接辺列、`G.edges()` は全辺列、`G.edge(id)` は元の辺。
Edge は `from, to, cost, id` を持つ。無向グラフの隣接辺は両方向に登録するが、同一辺IDを共有する。
重みなしの cost は1。自己ループと多重辺も表現可能。
手動構築中の Tree は一時的に木でなくてもよいが、木固有のメソッドは実行時に木であることを検証する。

## 探索とコールバック

```cpp
auto d = G.bfs(0);
auto d2 = G.bfs(vector<int>{0, 2});
auto d3 = H.dijkstra(0,
    graph::allow_edge([&](const auto& e) { return !blocked[e.id]; }),
    graph::edge_cost([&](const auto& e) { return e.cost + penalty[e.id]; }),
    graph::stop([&](int v, auto d) { return v == target; })
);

cout << d3[target] << '\n';
auto path = d3.path(target);
auto es = d3.edge_path(target);
```

コールバックはタグ付き可変長引数で指定する。指定順序は自由。同じタグは重複指定できない。
コールバックはテンプレートで受け取るため std::function による型消去は行わない。

| タグ | 引数 | タイミング |
|---|---|---|
| on_discover | v, d | 初回発見（始点も含む） |
| on_settle | v, d | 距離確定 |
| on_edge | edge | 許可された辺を調べる時 |
| on_relax | edge, old, next | 厳密な距離改善直後 |
| on_tie | edge, d | 同距離候補を発見 |
| on_finish | v | 全隣接辺の処理後 |
| allow_edge | edge -> bool | 辺を探索対象とするか |
| edge_cost | edge -> cost | 保存重みの代わりに使用する重み（BFSは常に1） |
| stop | v, d -> bool | 距離確定直後。trueで探索終了 |

上表は bfs / zero_one_bfs / dijkstra 用。DFSでは allow_edge, on_edge, stop に加えて、
on_enter(v,p), on_exit(v,p), on_tree_edge(edge), on_back_edge(edge), on_return(edge) が使用できる。
on_return は子の on_exit 後に親から子への辺で呼び出す。DFSの stop(v,depth) はフレーム処理前に評価する。
dfs_all は全頂点のDFS森を作る。無向辺の親辺はIDで判定するため多重辺を区別する。
Bellman-Ford / DAG最短路は allow_edge, edge_cost, on_relax を使用できる。
対応しないタグは呼ばれない。コールバックからグラフを変更してはならない。

距離型はBFSではint、重み付き探索では重み型とlong longの共通型。
未到達の距離は結果型の inf（numeric_limits の max）。
早期終了時 complete は false。未確定距離は暫定値であり、reachable(v) は確定済みの有限距離のみを表す。
Dijkstraの有効重みは非負、0-1 BFSは0または1。探索中に有効重みや許可辺を変えないこと。
最短経路数をon_relax/on_tieで集約する方法は正の重みを前提とする（0重みでは依存順に注意）。
距離や中間計算が型の表現範囲内に収まり、inf と衝突しないことを利用者が保証する。

## 一般グラフのアルゴリズム

| メソッド | 計算量 | 条件・結果 |
|---|---|---|
| bfs / dfs / dfs_all | O(N+M) | 全グラフ |
| zero_one_bfs | O(N+M) | 有効重み0,1 |
| dijkstra | O((N+M) log(N+M+1)) | 非負重み |
| bellman_ford | O(NM+N) | 負閉路の影響をnegativeで返す。有限距離はfinite(v) |
| floyd_warshall | O(N³+M) | 距離行列。負閉路の影響は伝播しない |
| connected_components | O(N+M) | 無向 |
| is_tree / is_bipartite | O(N+M) | 無向 |
| find_cycle | O(N+M) | optionalの頂点列・辺ID列 |
| scc | O(N+M) | 有向。idとgroups |
| condensation(scc_result) | O(N+M log(M+1)) | 縮約DAG、重複辺を除く |
| topological_sort | O(N+M) | 有向。閉路があればnullopt |
| dag_shortest_path | O(N+M) | DAG。負辺可 |
| lowlink | O(N+M+M log(M+1)) | 橋のID、関節点、ord、low。橋IDの整列を含む |
| biconnected_components | O(N+M log(M+1)) | 頂点二重連結成分と辺ID。孤立点・自己ループは単独ブロック |
| two_edge_connected_components | O(N+M+M log(M+1)) | 橋を除いた連結成分 |
| kruskal | O(N+M log(M+1)) | 最小全域森。cost, edge_ids, components |
| eulerian_trail | O(N+M) | optional。辺を全て一度ずつ通る路 |
| reversed | O(N+M) | 有向。辺ID順を維持 |

## 根付き木

```cpp
Tree T(N);
cin >> T;
auto R = T.rooted(0);
auto l = R.lca(u,v);
auto d = R.dist(u,v);
auto p = R.jump(u,v,k);
auto [a,b] = R.subtree_interval(v);
```

rooted は元グラフのスナップショットを所有するため、元グラフの破棄や変更の影響を受けない。
前計算は線形時間・線形空間。HLDのheavy-first Euler順を使い、別個のダブリング表を必要としない。
preorder/postorder は元の隣接リスト順。euler_order はHLD順。

- parent, parent_edge, depth, dist_from_root, subtree_size, children
- parents, parent_edges, depths, distances_from_root, subtree_sizes
- preorder, postorder, euler_order, in, out, vertex_at
- lca, kth_ancestor, jump, dist, edge_distance, on_path: O(log N)
- is_ancestor, subtree_interval: O(1)
- path, edge_path: 経路長に比例（LCA計算を含む）
- virtual_tree(vs): O(K log K + K log N)。元の頂点番号と経路重みを保持する補助木
- Tree/WTree の diameter, centroids, distance_from: O(N)。直径は非負重みのみ
- centroid_decomposition: O(N log N)。重心木における親の配列（根は-1）

```cpp
R.for_each_path(u, v, [&](int l, int r) {
    seg.apply(l, r, x);
});
R.for_each_path(u, v, [&](int l, int r, bool rev) {
    // 区間の方向も使う非可換集約
});
R.for_each_subtree(v, [&](int l, int r) {
    seg.apply(l, r, x);
});
```

path_segments / for_each_path は u から v の順番で半開区間を返す。rev=true は区間内の逆順。
最後の引数 edge_mode=true で辺の情報を子の位置に対応させる（LCAの位置を除く）。
for_each_subtree も edge_mode を指定可能。

## 汎用木DP

```cpp
auto op = [](long long a, long long b) { return max(a,b); };
auto put_edge = [](long long x, const auto& e) { return x + e.cost; };
auto put_vertex = [](long long x, int v) { return x; };
auto down = R.bottom_up_dp(op, 0LL, put_edge, put_vertex);
auto all = R.rerooting_dp(op, 0LL, put_edge, put_vertex);
// T.rerooting_dp(...) も可能
```

4引数形式は集約状態Sと頂点状態Vを異なる型にできる。
op: S×S→S、e: S、put_vertex: (S, 頂点)→V、put_edge: (V, 辺)→S。
put_edge にはDPを伝播する方向（子→親または親→子）の辺を渡す。
rerooting_dp は op の結合則・単位元を要求する。元の隣接リスト順を維持するため非可換モノイドも扱える。
演算と状態コピーが定数時間なら O(N)。各DP状態はコピー可能であることを要求する場合がある。

### 任意の頂点単位の遷移

```cpp
auto dp = R.bottom_up_dp<long long>(
    [&](int v, const auto& children) {
        long long x = A[v];
        for (const auto& [edge, value] : children) x += value;
        return x;
    }
);
```

1引数形式はDP型をテンプレート引数に指定する。葉ではchildrenが空。
childrenは親→子の辺と計算済みDPへのconst参照の列で、コールバック実行中のみ有効。
処理順は任意に変更できる（インデックスやポインタの列を整列する）。
全頂点の結果を保持するため、子のDPは破壊しない。

```cpp
auto dp = R.top_down_dp(0LL, [](long long x, const auto& e) {
    return x + e.cost;
});
```

## 旧実装との関係

旧 RootedTree.hpp、StaticRootedTree.hpp、Rerooting.hpp は Graph.hpp に統合したため廃止した。
根付き木は Tree / WTree の rooted() で生成する graph::RootedTree を利用する。
旧 API から移行する際は、辺リストの頂点番号（0-indexed）、辺の cost / id、木DPのコールバック形式に注意する。
既存の ImplicitDijkstra.hpp は暗黙グラフ・状態空間探索専用として独立させる。

## テスト

リポジトリのルートで次を実行する。

```sh
g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=undefined C++/tests/graph_test.cpp -o /tmp/graph_test
/tmp/graph_test
```

clang++ でも同様に実行できる。GitHub Actionsには両コンパイラの検証を設定している。
