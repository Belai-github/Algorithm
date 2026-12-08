# 最短路

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

## アルゴリズムの選択

| 辺の条件                   | メソッド                                | 計算量の目安    |
| -------------------------- | --------------------------------------- | --------------- |
| すべて同じ長さとして数える | [bfs](#bfs)                             | O(N+M)          |
| 0 または 1                 | [zero_one_bfs](#zero_one_bfs)           | O(N+M)          |
| 非負                       | [dijkstra](#dijkstra)                   | O(N+M log(M+2)) |
| 負辺あり                   | [bellman_ford](#bellman_ford)           | O(N(N+M))       |
| 有向非巡回グラフ（DAG）    | [dag_shortest_path](#dag_shortest_path) | O(N+M)          |
| 全頂点対                   | [floyd_warshall](#floyd_warshall)       | O(N³+M)         |

BFS・0-1 BFS・Dijkstra法では、単一始点と多始点の両方を指定できます。多始点では最も近い始点からの距離を求めます。始点の重複を許し、空の始点列では全頂点が未到達になります。

探索条件と通知処理は[コールバック](traversal.md#コールバックの指定方法)で指定します。各最短路の結果型は[探索結果型](search_result.md#shortestpathresult)を参照してください。

## bfs

```cpp
template<class... O>
graph::ShortestPathResult<int> bfs(int s, O... options) const;
template<class... O>
graph::ShortestPathResult<int> bfs(const vector<int>& sources, O... options) const;
```

始点から各頂点までの最小の辺数を求めます。重み付きグラフでも各辺を長さ 1 として扱います。

**戻り値**：[ShortestPathResult](search_result.md#shortestpathresult)。

**制約**：始点が有効な頂点番号であること。

**計算量**：O(N+M+K)。K は指定した始点数（単一始点なら1）。

```cpp
auto d = G.bfs(0);
auto d2 = G.bfs(vector<int>{0, 3});
```

## zero_one_bfs

```cpp
template<class... O>
graph::ShortestPathResult<D> zero_one_bfs(int s, O... options) const;
template<class... O>
graph::ShortestPathResult<D> zero_one_bfs(const vector<int>& sources, O... options) const;
```

辺の重みが 0 または 1 のグラフの最短距離を求めます。

**戻り値**：[ShortestPathResult](search_result.md#shortestpathresult)。

**制約**：有効な始点。探索対象となる辺の重みが 0 または 1 であること。

**計算量**：O(N+M+K)。K は始点数。

## dijkstra

```cpp
template<class... O>
graph::ShortestPathResult<D> dijkstra(int s, O... options) const;
template<class... O>
graph::ShortestPathResult<D> dijkstra(const vector<int>& sources, O... options) const;
```

始点から各頂点への最短距離を求めます。

**戻り値**：[ShortestPathResult](search_result.md#shortestpathresult)。

**制約**：有効な始点。探索対象となる辺の重みが非負であること。実数を使用する場合は有限値とし、丸め誤差に注意してください。

**計算量**：O(N+K+(M+K) log(M+K+2))。単一始点の場合は O(N+M log(M+2))。

```cpp
auto d = G.dijkstra(s);
if (d.reachable(t)) {
    cout << d[t] << '\n';
    auto vertices = d.path(t);
    auto edges = d.edge_path(t);
}
```

## bellman_ford

```cpp
template<class... O>
graph::BellmanFordResult<D> bellman_ford(int s, O... options) const;
```

負辺を含むグラフで、始点から各頂点への最短距離を求めます。始点から到達できる負閉路と、その影響を受ける頂点を検出します。

**戻り値**：[BellmanFordResult](search_result.md#bellmanfordresult)。

**制約**：有効な始点。負の重みを扱う場合は負の値を表現できる距離型を使い、負閉路がある場合の中間値も表現範囲内に収めること。

**計算量**：O(N(N+M))。

```cpp
auto d = G.bellman_ford(s);
if (!d.reachable(t)) {
    // 未到達
} else if (d.negative[t]) {
    // 最短距離が負の無限大
} else {
    cout << d[t] << '\n';
}
```

## floyd_warshall

```cpp
vector<vector<D>> floyd_warshall() const;
```

Floyd-Warshall法で全頂点対最短路を求めます。戻り値 `d[u][v]` は u から v への距離です。多重辺は最小の重みを採用します。未到達は `std::numeric_limits<D>::max()` です。

**制約**：負辺を許しますが、有限の最短距離を結果として利用するには、その頂点対の経路上に負閉路が存在しないことが必要です。

負閉路がある場合は `d[v][v] < 0` となる頂点を用いて検出できます。ただし、負閉路の影響を受ける頂点対への伝播や負の無限大への置換は行いません。

**計算量**：時間 O(N³+M)、空間 O(N²)。

## dag_shortest_path

```cpp
template<class... O>
graph::ShortestPathResult<D> dag_shortest_path(int s, O... options) const;
```

有向非巡回グラフ（DAG）で、始点から各頂点への最短距離を求めます。負辺も扱えます。

**戻り値**：[ShortestPathResult](search_result.md#shortestpathresult)。

**制約**：元のグラフ全体がDAGであり、始点が有効な頂点番号であること。

**例外**：`allow_edge` の指定にかかわらず、元のグラフに閉路があれば `std::domain_error` を送出します。

**計算量**：O(N+M)。
