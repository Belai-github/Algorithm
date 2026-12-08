# 根付き木

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

## rooted

```cpp
graph::RootedTree<GType> G.rooted(int root = 0) const;
```

無向木を `root` で根付けた `graph::RootedTree` を返します。親、深さ、部分木サイズ、根からの距離、HLD（重軽分解）を前計算します。LCA、祖先検索、経路分解はこの前計算を利用します。

**戻り値**：元のグラフの独立したコピーを所有する根付き木。頂点番号と辺IDは元のグラフと共通です。

**制約**：有効な無向木であり、root が有効な頂点番号であること。`Tree`、`WTree` のほか、実際に木となっている `Graph`、`WGraph` からも構築できます。木でなければ `std::invalid_argument` を送出します。

**計算量**：時間・空間ともに O(N)。

```cpp
Tree T(N);
cin >> T;

auto R = T.rooted(0);
int a = R.lca(u, v);
```

以下では `R` を根付き木のオブジェクトとします。各頂点番号は有効な範囲にあるものとします。

## 基本情報

次のメソッドはすべて O(1) で情報を取得します。配列を返すものは読み取り専用の参照です。

| シグネチャ                                 | 戻り値                     |
| ------------------------------------------ | -------------------------- |
| `int R.n()`                                | 頂点数                     |
| `int R.root()`                             | 根の頂点番号               |
| `const GType& R.graph()`                   | 所有する元グラフ           |
| `int R.parent(int v)`                      | 親頂点。根なら -1          |
| `int R.parent_edge(int v)`                 | 親辺のID。根なら -1        |
| `int R.depth(int v)`                       | 根からの辺数               |
| `D R.dist_from_root(int v)`                | 根からの辺重みの総和       |
| `int R.subtree_size(int v)`                | v 自身を含む部分木の頂点数 |
| `const vector<Edge>& R.children(int v)`    | v から各子に向かう辺       |
| `const vector<int>& R.parents()`           | 親配列                     |
| `const vector<int>& R.parent_edges()`      | 親辺の配列                 |
| `const vector<int>& R.depths()`            | 深さの配列                 |
| `const vector<D>& R.distances_from_root()` | 根からの距離配列           |
| `const vector<int>& R.subtree_sizes()`     | 部分木サイズの配列         |
| `const vector<int>& R.preorder()`          | DFSの行きがけ順            |
| `const vector<int>& R.postorder()`         | DFSの帰りがけ順            |
| `const vector<int>& R.euler_order()`       | HLDの頂点順                |

### 頂点の処理順

| API | 順序 |
| --- | --- |
| `children(v)` | 元の隣接リスト順 |
| `preorder()` | 元の隣接リスト順でのDFSの行きがけ順 |
| `postorder()` | 元の隣接リスト順でのDFSの帰りがけ順 |
| `euler_order()` | 重い子を優先するDFSの行きがけ順（[HLD](hld.md)） |

## lca / dist / edge_distance / is_ancestor / on_path

| シグネチャ                            | 戻り値                                    | 計算量   |
| ------------------------------------- | ----------------------------------------- | -------- |
| `int R.lca(int u, int v)`             | u、v の最近共通祖先                       | O(log N) |
| `D R.dist(int u, int v)`              | u–v 間の辺の重みの総和                    | O(log N) |
| `int R.edge_distance(int u, int v)`   | u–v 間の辺数                              | O(log N) |
| `bool R.is_ancestor(int u, int v)`    | u が v の祖先か（u=v を含む）             | O(1)     |
| `bool R.on_path(int u, int v, int x)` | x が u–v 間の経路上にあるか（両端を含む） | O(log N) |

木では任意の2頂点間の単純路が一意です。`dist` はその単純路の重みの総和を返します。重みなしなら `edge_distance` と値が一致します。負の重みを含む木でも単純路の重みを求められます。

## kth_ancestor / jump

```cpp
(1) int R.kth_ancestor(int v, long long k) const;
(2) int R.jump(int v, long long k) const;
(3) int R.jump(int u, int v, long long k) const;
```

- (1)、(2)：頂点 v から根に向かって k 本の辺を進んだ頂点。
- (3)：頂点 u から頂点 v へ向かう単純路に沿って k 本の辺を進んだ頂点。

k が0なら出発頂点、指定できる最大値なら到着頂点を返します。負の k や経路の辺数を超える k に対しては -1 を返します。

**計算量**：O(log N)。

## path / edge_path

```cpp
vector<int> R.path(int u, int v) const;
vector<int> R.edge_path(int u, int v) const;
```

u から v への単純路の頂点列、または辺ID列を返します。u=v の場合は頂点列が `{u}`、辺ID列が空配列になります。

**計算量**：O(log N+L)。L は経路の辺数。
