# 探索結果型

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

## ShortestPathResult

```cpp
template<class D>
struct ShortestPathResult {
    static constexpr D inf = std::numeric_limits<D>::max();
    vector<D> dist;
    vector<int> parent, parent_edge;
    vector<unsigned char> settled;
    bool complete;

    D operator[](int v) const;
    bool reachable(int v) const;
    vector<int> path(int v) const;
    vector<int> edge_path(int v) const;
};
```

BFS、0-1 BFS、Dijkstra法、DAG最短路の戻り値です。各配列の長さは N（頂点数）です。

| メンバ                  | 意味                                                 |
| ----------------------- | ---------------------------------------------------- |
| `dist[v]` / `result[v]` | 距離。未発見なら `inf`                               |
| `parent[v]`             | 採用した最短路で v の直前の頂点。始点・未発見なら -1 |
| `parent_edge[v]`        | 採用した最短路で v に入る辺ID。始点・未発見なら -1   |
| `settled[v]`            | 距離が確定していれば 1                               |
| `complete`              | 早期終了していなければ `true`                        |
| `reachable(v)`          | 距離が確定し、かつ有限なら `true`                    |
| `path(v)`               | 始点から v までの頂点列（両端を含む）                |
| `edge_path(v)`          | 始点から v までに通る辺ID列                          |

**制約**：v は有効な頂点番号。

**計算量**：各頂点の情報取得は O(1)。経路復元は経路長に比例します。

### 経路復元

| 頂点 v の状態 | `path(v)` | `edge_path(v)` |
| --- | --- | --- |
| 始点 | 始点のみ | 空配列 |
| 距離が確定した始点以外の頂点 | 最短路の頂点列 | 最短路の辺ID列 |
| 未確定または未到達 | 空配列 | 空配列 |

最短路が複数存在する場合は探索で採用した1本を返します。辞書順最小の経路は保証しません。

### 早期終了

`complete == false` の場合、`dist` に暫定距離が含まれることがあります。`reachable(v)` が真の頂点について距離を利用できます。偽の場合は未到達か未確定です。

## BellmanFordResult

```cpp
template<class D>
struct BellmanFordResult : ShortestPathResult<D> {
    vector<unsigned char> negative;
    bool reachable(int v) const;
    bool finite(int v) const;
    bool has_negative_cycle() const;
    vector<int> path(int v) const;
    vector<int> edge_path(int v) const;
};
```

| 条件               | 意味                           |
| ------------------ | ------------------------------ |
| `!reachable(v)`    | 始点から到達できない           |
| `negative[v] != 0` | 到達可能な負閉路の影響を受ける |
| `finite(v)`        | 有限の最短距離が存在する       |

`reachable(v)` は負閉路の影響を受ける頂点も含め、始点から到達可能かを表します。

| 頂点 v の状態 | `dist[v]` | `path(v)` / `edge_path(v)` |
| --- | --- | --- |
| 到達不能 | `inf` | 空配列 |
| 有限の最短距離が存在 | 最短距離 | 経路 |
| 負閉路の影響を受ける | 計算途中の値 | 空配列 |

有限の最短距離を利用する場合は `finite(v)` を判定します。

`has_negative_cycle()` は始点から到達可能な負閉路の有無を返します。計算量は O(N) です。
