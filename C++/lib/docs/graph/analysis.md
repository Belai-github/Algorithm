# グラフの解析・変換

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

## connected_components

```cpp
vector<vector<int>> G.connected_components() const;
```

無向グラフを連結成分に分解します。各内側の配列は1つの連結成分に属する頂点番号の列です。孤立頂点も1つの成分になります。

**制約**：無向グラフ。

**計算量**：O(N+M)。

## is_tree / validate_tree

```cpp
bool G.is_tree() const;
void G.validate_tree() const;
```

頂点数が1以上、辺数が N−1、全頂点が連結という条件を満たすか判定します。`validate_tree()` は木でなければ `std::invalid_argument` を送出します。

**制約**：無向グラフ。

**計算量**：O(N+M)。

## is_bipartite

```cpp
bool G.is_bipartite() const;
```

二部グラフなら `true`、そうでなければ `false` を返します。自己ループが存在するグラフは二部グラフではありません。

**制約**：無向グラフ。

**計算量**：O(N+M)。

## find_cycle

```cpp
optional<graph::TrailResult> G.find_cycle() const;
```

閉路を1つ検出します。閉路が存在しなければ `nullopt` を返します。

```cpp
struct TrailResult {
    vector<int> vertices;
    vector<int> edge_ids;
};
```

`vertices` は閉路の頂点列で、始点と終点は同じです。`edge_ids[i]` は `vertices[i]` から `vertices[i+1]` へ進む辺のIDです。自己ループも、無向の多重辺2本でできる閉路も検出対象です。

**計算量**：O(N+M)。

## scc

```cpp
graph::SCCResult G.scc() const;

struct SCCResult {
    vector<int> id;
    vector<vector<int>> groups;
};
```

有向グラフを強連結成分に分解します。`groups[i]` は成分 i の頂点列、`id[v]` は頂点 v の成分IDです。異なる成分間の辺 u → v について `id[u] < id[v]` となるトポロジカル順に成分IDが割り当てられます。

**制約**：有向グラフ。

**計算量**：O(N+M)。

```cpp
auto s = G.scc();
if (s.id[u] == s.id[v]) {
    // u と v は同じ強連結成分
}
```

## condensation

```cpp
DiGraph G.condensation(const graph::SCCResult& s) const;
```

強連結成分を頂点とする重みなし有向非巡回グラフ（DAG）を返します。異なる成分間に元の辺が存在する場合、対応する縮約頂点間に1本の辺を登録します。縮約辺には新しい辺IDを割り当てます。

**制約**：有向グラフ。s は同じグラフの現在の構造から得た `scc()` の結果であること。

**計算量**：O(N+M log(M+2))。

## topological_sort

```cpp
optional<vector<int>> G.topological_sort() const;
```

すべての辺 u → v について u が v より先に現れる頂点順序を返します。閉路がある場合は `nullopt` を返します。空グラフでは空の頂点列を持つ有効な結果を返します。

**制約**：有向グラフ。

**計算量**：O(N+M)。

```cpp
auto ord = G.topological_sort();
if (ord) {
    for (int v : *ord) {
        // DAG上のDP
    }
}
```

## lowlink

```cpp
graph::LowLinkResult G.lowlink() const;

struct LowLinkResult {
    vector<int> ord, low, bridges, articulation_points;
};
```

無向グラフに対してLowLinkを計算し、橋と関節点を求めます。橋とは削除すると連結成分数が増える辺、関節点とは削除すると連結成分数が増える頂点です。

| メンバ                | 内容                                                                 |
| --------------------- | -------------------------------------------------------------------- |
| `ord[v]`              | DFSで頂点 v を発見した順番（0-indexed）                              |
| `low[v]`              | DFS木の辺を下向きに進み、高々1本の後退辺を使って到達できる最小の ord |
| `bridges`             | 橋の辺ID（昇順）                                                     |
| `articulation_points` | 関節点の頂点番号（昇順）                                             |

**制約**：無向グラフ。

**計算量**：O(N+M+B log(B+2))。B は橋の数です。橋IDの整列を含みます。

## biconnected_components

```cpp
graph::BiconnectedResult G.biconnected_components() const;

struct BiconnectedResult {
    vector<vector<int>> vertices, edge_ids;
};
```

頂点二重連結成分（ブロック）を列挙します。`vertices[i]` と `edge_ids[i]` は同じブロックの頂点列と辺ID列です。

関節点は複数のブロックに属することがあります。橋は2頂点・1辺のブロック、孤立点は1頂点・0辺のブロックとして返します。自己ループは1頂点・1辺の独立したブロックとして扱います。

**制約**：無向グラフ。

**計算量**：O(N+M log(M+2))。各ブロックの頂点列の整列と重複除去を含みます。

## two_edge_connected_components

```cpp
vector<vector<int>> G.two_edge_connected_components() const;
```

橋をすべて除去した後の連結成分を返します。各頂点はちょうど1つの成分に属します。

**制約**：無向グラフ。

**計算量**：O(N+M+B log(B+2))。B は橋の数。

## kruskal

```cpp
graph::MSTResult<D> G.kruskal() const;

template<class D>
struct MSTResult {
    D cost;
    vector<int> edge_ids;
    int components;
    bool connected() const;
};
```

Kruskal法で最小全域森を求めます。グラフが連結なら最小全域木になります。非連結なら各連結成分の最小全域木を求めます。

- `cost`：採用辺の重みの総和。
- `edge_ids`：採用した辺ID。
- `components`：連結成分数。
- `connected()`：成分数が1以下なら真（空グラフも真）。

**制約**：無向グラフ。負の重みも使用できます。

**計算量**：O(N+M log(M+2))。

## eulerian_trail

```cpp
optional<graph::TrailResult> G.eulerian_trail(int start = -1) const;
```

全辺をちょうど1回ずつ通るEuler路を構築します。存在しない場合は `nullopt` を返します。頂点を複数回通ることは可能です。

`start = -1` なら始点を自動選択します。始点を明示した場合は、その頂点から出発するEuler路を求めます。成功時は `vertices` と `edge_ids` を通過順に返します（[TrailResult](#find_cycle)）。

辺が0本の場合、頂点が存在すれば1頂点だけの路を返し、頂点も0個なら両方の配列が空になります。

**制約**：start は -1 または有効な頂点番号。

**計算量**：O(N+M)。

## reversed

```cpp
GType G.reversed() const;
```

すべての辺の向きを反転したグラフを返します。重みと辺IDを維持します。

**制約**：有向グラフ。

**計算量**：O(N+M)。
