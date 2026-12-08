# 構築・辺の操作

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

## コンストラクタ

```cpp
(1) GType G(int n);
(2) GType G(int n, int m);
(3) GType G(int n, graph::zero_based_t);
(4) GType G(int n, int m, graph::zero_based_t);
(5) GType G(int n, const vector<pair<int, int>>& edges);
(6) GType G(int n, const vector<tuple<int, int, C>>& edges);
```

- (1)：n 頂点の空グラフを作ります。辺は `add_edge` で追加できます。
- (2)：n 頂点、0 辺のグラフを作り、後のストリーム入力で読み込む辺数を m に設定します。
- (3)、(4)：それぞれ (1)、(2) と同じですが、ストリーム入力を 0-indexed にします。第2引数または第3引数に `graph::zero_based` を渡します。
- (5)：重みなしグラフを辺リストから構築します。
- (6)：重み付きグラフを辺リストから構築します。

(1)、(3) で木の型を使うと、予定入力辺数は n−1 になります。一般グラフでは 0 です。引数なしで構築した場合の頂点数は、一般グラフでは 0、木では 1 です。

**制約**

- n は 0 以上。木の型では 1 以上。
- m は 0 以上。木の型で明示する場合は n−1。
- (5)、(6) の頂点番号は 0-indexed。木の型では有効な木を構成すること。
- (5) は重みなし、(6) は重み付きの型でのみ利用可能。

**計算量**

- (1)〜(4)：O(N) の初期化。m を指定すると辺リスト用に O(m) の容量を確保します。
- (5)、(6)：O(N+M)。

**使用例**

```cpp
Graph G(N, M);
Tree T(N);
WGraph H(3, vector<tuple<int, int, long long>>{
    {0, 1, 5}, {1, 2, 7}
});
```

## operator>>

```cpp
istream& operator>>(istream& is, GType& G);
```

コンストラクタで設定した予定入力辺数だけ辺を読み込みます。重みなしなら各辺について `u v`、重み付きなら `u v w` の形式です。

**結果**

- 成功：辺を入力内容で置換し、入力順に 0 から辺IDを割り当てます。
- 失敗：ストリームに `failbit` を設定し、元のグラフを保持します。不完全な入力、範囲外の頂点番号、木の型に対する不正な木が該当します。

**計算量**：O(N+M)。既存の辺を置換する場合は、その破棄にかかる時間も含みます。

```cpp
WGraph G(N, M);
cin >> G;

Tree T(N);
cin >> T; // N-1 本

DiGraph H(N, M, graph::zero_based);
cin >> H;
```

## add_edge

```cpp
(1) int G.add_edge(int u, int v);
(2) int G.add_edge(int u, int v, C w = 1);
```

辺 u → v を追加し、その辺IDを返します。無向グラフでは逆方向も隣接リストに登録します。両方向は同じ辺IDを共有します。

**制約**：u、v は有効な頂点番号。(1) は重みなし、(2) は重み付きの型で利用可能。重み付きの型で重みを省略すると 1 になります。木を手動構築する場合は、木専用APIを呼ぶ前に有効な木を完成させてください。

**計算量**：償却 O(1)。

## 辺と隣接リストの参照

```cpp
struct Edge {
    int from, to;
    C cost;
    int id;
};

int G.n() const;
int G.m() const;
const vector<Edge>& G.edges() const;
const Edge& G.edge(int id) const;
const vector<Edge>& operator[](int v) const;
int G.degree(int v) const;
```

| API         | 戻り値                                 |
| ----------- | -------------------------------------- |
| `n()`       | 頂点数                                 |
| `m()`       | 現在の登録辺数 |
| `edges()`   | 登録順の全辺。無向辺も1本につき1要素   |
| `edge(id)`  | 登録時の向きの辺                       |
| `G[v]`      | v を始点とする隣接辺の配列             |
| `degree(v)` | 隣接辺数。有向なら出次数               |

無向グラフの自己ループは全辺リストに1回、隣接リストに2回登録されます。重みなしの辺の `cost` は 1 です。

```cpp
int id = G.add_edge(0, 1);
for (const auto& e : G[1]) {
    // 無向なら e.from == 1, e.to == 0, e.id == id
    cout << e.to << ' ' << e.cost << '\n';
}
```

**制約**：頂点番号・辺IDが有効であること。辺の追加やグラフの再入力・代入により、取得した参照やイテレータが無効になる場合があります。

**計算量**：各取得は O(1)。隣接辺全体の列挙は隣接辺数に比例します。
