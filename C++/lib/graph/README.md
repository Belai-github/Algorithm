# Graph Library

競技プログラミング用のグラフ・木ライブラリです。有向グラフ、無向グラフ、重み付きグラフ、木を共通の型で表現します。

グラフを構築した後、最短路、連結成分、木上の経路クエリなどのアルゴリズムをメンバ関数として利用できます。探索や木DPには関数オブジェクトを渡すことができ、問題固有の処理を探索手順から分離できます。

## 目次

| 分類                                       | API                                                                                                                                                                                                                                                                                                                                                                                                                                     |
| ------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [使い方・共通仕様](#getting-started)       | 型エイリアス、入力規則、計算量の表記                                                                                                                                                                                                                                                                                                                                                                                                    |
| [構築と辺の操作](#construction)            | [コンストラクタ](#constructor)、[operator>>](#stream-input)、[add_edge](#add_edge)、[辺の参照](#edge-access)                                                                                                                                                                                                                                                                                                                            |
| [探索・最短路](#shortest-path)             | [bfs](#bfs)、[zero_one_bfs](#zero_one_bfs)、[dijkstra](#dijkstra)、[bellman_ford](#bellman_ford)、[floyd_warshall](#floyd_warshall)、[dag_shortest_path](#dag_shortest_path)                                                                                                                                                                                                                                                            |
| [探索結果とコールバック](#search-results) | [ShortestPathResult](#shortest-result)、[BellmanFordResult](#bellman-result)、[コールバック](#callbacks)、[dfs / dfs_all](#dfs)                                                                                                                                                                                                                                                                                                         |
| [グラフの解析・変換](#graph-algorithms)    | [connected_components](#connected_components)、[is_tree](#is_tree)、[is_bipartite](#is_bipartite)、[find_cycle](#find_cycle)、[scc](#scc)、[condensation](#condensation)、[topological_sort](#topological_sort)、[lowlink](#lowlink)、[biconnected_components](#biconnected_components)、[two_edge_connected_components](#two_edge_connected_components)、[kruskal](#kruskal)、[eulerian_trail](#eulerian_trail)、[reversed](#reversed) |
| [根付き木](#rooted-tree)                   | [rooted](#rooted)、[基本情報](#rooted-info)、[lca・dist](#lca)、[jump](#jump)、[経路復元](#tree-path)、[HLD・部分木区間](#hld)、[virtual_tree](#virtual_tree)                                                                                                                                                                                                                                                                           |
| [木全体の解析](#tree-algorithms)           | [distance_from](#distance_from)、[diameter](#diameter)、[centroids](#centroids)、[centroid_decomposition](#centroid_decomposition)                                                                                                                                                                                                                                                                                                      |
| [汎用木DP](#tree-dp)                       | [bottom_up_dp（4引数）](#bottom-up-monoid)、[bottom_up_dp（1引数）](#bottom-up-transition)、[top_down_dp](#top_down_dp)、[rerooting_dp](#rerooting_dp)                                                                                                                                                                                                                                                                                  |
| [使用例](#examples)                        | BFS、最短経路数、辺の除外、木DP、HLD                                                                                                                                                                                                                                                                                                                                                                                                    |
| [旧APIからの移行・テスト](#migration)      | 移行表、テストの実行                                                                                                                                                                                                                                                                                                                                                                                                                    |

<a name="getting-started"></a>

## 1. 使い方・共通仕様

### インクルード

C++20以降を使用します。必要なヘッダは `Graph.hpp` のみです。AC Libraryや共通テンプレートへの依存はありません。

```cpp
#include "Graph.hpp"
```

リポジトリのルートからコンパイルする場合は、インクルードパスを指定します。

```sh
g++ -std=c++20 -O2 -I 'C++/lib' main.cpp -o main
```

### 最初の使用例

頂点数 N、辺数 M の無向グラフを読み込み、頂点 0 からの最短距離を求めます。

```cpp
#include <iostream>
#include "Graph.hpp"
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    Graph G(N, M);
    cin >> G;

    auto d = G.bfs(0);
    for (int v = 0; v < N; ++v) {
        cout << (d.reachable(v) ? d[v] : -1) << '\n';
    }
}
```

入力例：

```text
5 3
1 2
2 3
1 4
```

出力例：

```text
0
1
2
1
-1
```

### 型の選択

グラフの型は次のクラステンプレートで決まります。

```cpp
template<bool Directed = false, class Cost = void, bool IsTree = false>
using BasicGraph = graph::BasicGraph<Directed, Cost, IsTree>;
```

- `Directed`：有向グラフなら `true`、無向グラフなら `false`。
- `Cost`：辺の重みの型。重みなしの場合は `void`。
- `IsTree`：無向木を扱う場合は `true`。木専用のAPIが利用可能になります。

通常は次の型エイリアスを使用します。いずれもグローバル名前空間に定義されています。

| 型         | 有向性 | 重み        | 木専用API |
| ---------- | ------ | ----------- | --------- |
| `Graph`    | 無向   | なし        | なし      |
| `DiGraph`  | 有向   | なし        | なし      |
| `WGraph`   | 無向   | `long long` | なし      |
| `WDiGraph` | 有向   | `long long` | なし      |
| `Tree`     | 無向   | なし        | あり      |
| `WTree`    | 無向   | `long long` | あり      |

重みの型を変更する場合は `BasicGraph` を直接指定します。

```cpp
BasicGraph<true, double> G(N, M);  // 実数重み付き有向グラフ
BasicGraph<false, int, true> T(N); // int 重み付き無向木
```

**制約**

- `Cost` は `void` または `bool` 以外の算術型です。符号なし型を使用する場合は減算や負の重みを扱う演算に注意してください。
- `Directed = true` と `IsTree = true` は同時に指定できません。
- 木専用APIは、実際のグラフが連結かつ閉路を持たないことを要求します。型を `Tree` にしただけでは、手動追加した辺が木を構成するとは限りません。
- N は頂点数、M は実際に登録された辺数です。頂点番号は 0 以上 N 未満、辺IDは 0 以上 M 未満です。
- ストリーム入力だけは既定で 1-indexed です。それ以外の構築・操作・戻り値は 0-indexed です。
- 区間は半開区間 `[l, r)` で表します。
- 明記しない限り、一般グラフは多重辺・自己ループ・非連結なグラフを扱えます。
- 以下では `vector`、`pair`、`tuple`、`optional` などの標準ライブラリの型について `std::` を省略します。結果型やコールバックは `graph::` 名前空間にあります。
- 頂点数・辺数・インデックスは `int` の範囲に収まる必要があります。実際に扱える大きさはメモリ容量にも依存します。
- 計算量は、辺の重みの演算、コールバック、DP状態のコピー・ムーブなどが定数時間である場合を基本とします。これらに追加の時間がかかる場合は別途加算してください。

以降、 `GType` は、グラフの型（`Graph`、`DiGraph`、`WGraph`、`WDiGraph`、`Tree`、`WTree` など）を総称するための仮の型名として用います。

例えば、`GType G(int n, int m);` という表記は、無向グラフであれば `Graph G(N, M);`、重み付き無向グラフであれば `WGraph G(N, M);` に対応します。

### 重み型と距離型

`GType` には次の型が定義されています。

| 型・定数               | 内容                                          |
| ---------------------- | --------------------------------------------- |
| `GType::cost_type`     | `Cost = void` なら `int`、それ以外なら `Cost` |
| `GType::distance_type` | `std::common_type_t<cost_type, long long>`    |
| `GType::directed`      | 有向グラフか                                  |
| `GType::weighted`      | 重み付きグラフか                              |
| `GType::is_tree_type`  | 木専用の型か                                  |

BFSの距離型は常に `int` です。0-1 BFS、Dijkstra法、Bellman-Ford法、DAG最短路では、実際に使用する重み型と `long long` の共通型を距離型とします。重みをコールバックで変更した場合は、その戻り値の型が基準になります。

以下では距離・重みの集約結果の型を `D`、保存される辺の重みの型を `C` と表記します。未到達を表す値には距離型の最大値 `std::numeric_limits<D>::max()` を用います。有限の距離、重みの総和、途中の加減算は型の表現範囲内に収め、未到達の値と衝突しないようにしてください。オーバーフローをすべてのAPIで検出するわけではありません。

<a name="construction"></a>

## 2. 構築と辺の操作

<a name="constructor"></a>

### コンストラクタ

以下の `G` は使用するグラフ型のオブジェクトです。

```cpp
(1) GType G(int n);
(2) GType G(int n, int m);
(3) GType G(int n, graph::zero_based_t);
(4) GType G(int n, int m, graph::zero_based_t);
(5) GType G(int n, const vector<pair<int, int>>& edges);
(6) GType G(int n, const vector<tuple<int, int, C>>& edges);
```

- (1)：n 頂点、0 辺のグラフを作ります。後から `add_edge` で辺を追加できます。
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

<a name="stream-input"></a>

### operator>>

```cpp
istream& operator>>(istream& is, GType& G);
```

コンストラクタで設定した予定入力辺数だけ辺を読み込みます。重みなしなら各辺について `u v`、重み付きなら `u v w` の形式です。頂点数や辺数は読み込みません。

入力成功時は、既存の辺をすべて置換します。辺IDは入力順に 0 から割り当てます。不完全な入力、範囲外の頂点番号、木の型に対する不正な木などでは入力ストリームを失敗状態にし、元のグラフを保持します。

**計算量**：O(N+M)。既存の辺を置換する場合は、その破棄にかかる時間も含みます。

```cpp
WGraph G(N, M);
cin >> G;

Tree T(N);
cin >> T; // N-1 本

DiGraph H(N, M, graph::zero_based);
cin >> H;
```

<a name="add_edge"></a>

### add_edge

```cpp
(1) int G.add_edge(int u, int v);
(2) int G.add_edge(int u, int v, C w = 1);
```

辺 u → v を追加し、その辺IDを返します。無向グラフでは逆方向も隣接リストに登録します。両方向は同じ辺IDを共有します。

**制約**：u、v は有効な頂点番号。(1) は重みなし、(2) は重み付きの型で利用可能。重み付きの型で重みを省略すると 1 になります。木を手動構築する場合は、木専用APIを呼ぶ前に有効な木を完成させてください。

**計算量**：償却 O(1)。

<a name="edge-access"></a>

### 辺と隣接リストの参照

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
const vector<Edge>& G[v] const; // operator[] の概念的な表記
int G.degree(int v) const;
```

| API         | 戻り値                                 |
| ----------- | -------------------------------------- |
| `n()`       | 頂点数                                 |
| `m()`       | 現在の登録辺数（予定入力辺数ではない） |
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

<a name="shortest-path"></a>

## 3. 探索・最短路

### アルゴリズムの選択

| 辺の条件                   | メソッド                                | 計算量の目安    |
| -------------------------- | --------------------------------------- | --------------- |
| すべて同じ長さとして数える | [bfs](#bfs)                             | O(N+M)          |
| 0 または 1                 | [zero_one_bfs](#zero_one_bfs)           | O(N+M)          |
| 非負                       | [dijkstra](#dijkstra)                   | O(N+M log(M+2)) |
| 負辺あり                   | [bellman_ford](#bellman_ford)           | O(N(N+M))       |
| 有向非巡回グラフ（DAG）    | [dag_shortest_path](#dag_shortest_path) | O(N+M)          |
| 全頂点対                   | [floyd_warshall](#floyd_warshall)       | O(N³+M)         |

BFS・0-1 BFS・Dijkstra法は多始点探索に対応します。始点を複数指定した場合は、いずれかの始点からの最短距離を求めます。

<a name="bfs"></a>

### bfs

```cpp
graph::ShortestPathResult<int> G.bfs(int s, Options... options) const;
graph::ShortestPathResult<int> G.bfs(const vector<int>& sources, Options... options) const;
```

幅優先探索により、始点から各頂点までに必要な最小の辺数を求めます。保存されている辺の重みは無視します。

**制約**：始点が有効な頂点番号であること。多始点版では始点の重複を許します。空配列なら全頂点が未到達です。

**計算量**：O(N+M+K)。K は指定した始点数（単一始点なら1）。

**戻り値**：[ShortestPathResult](#shortest-result)。

```cpp
auto d = G.bfs(0);
auto d2 = G.bfs(vector<int>{0, 3});
```

<a name="zero_one_bfs"></a>

### zero_one_bfs

```cpp
graph::ShortestPathResult<D> G.zero_one_bfs(int s, Options... options) const;
graph::ShortestPathResult<D> G.zero_one_bfs(const vector<int>& sources, Options... options) const;
```

辺の重みが 0 または 1 のグラフで、deque を用いて最短距離を求めます。

**制約**：有効な始点。探索対象となる辺の重みが 0 または 1 であること。

**計算量**：O(N+M+K)。K は始点数。

**戻り値**：[ShortestPathResult](#shortest-result)。

<a name="dijkstra"></a>

### dijkstra

```cpp
graph::ShortestPathResult<D> G.dijkstra(int s, Options... options) const;
graph::ShortestPathResult<D> G.dijkstra(const vector<int>& sources, Options... options) const;
```

優先度付きキューを用いて、始点から各頂点への最短距離を求めます。

**制約**：有効な始点。探索対象となる辺の重みが非負であること。実数を使用する場合は有限値とし、丸め誤差に注意してください。

**計算量**：O(N+K+(M+K) log(M+K+2))。単一始点の場合は O(N+M log(M+2))。

**戻り値**：[ShortestPathResult](#shortest-result)。

```cpp
auto d = G.dijkstra(s);
if (d.reachable(t)) {
    cout << d[t] << '\n';
    auto vertices = d.path(t);
    auto edges = d.edge_path(t);
}
```

BFS、0-1 BFS、Dijkstra法のイベント通知や探索条件は、[コールバックの節](#callbacks)を参照してください。

<a name="bellman_ford"></a>

### bellman_ford

```cpp
graph::BellmanFordResult<D> G.bellman_ford(int s, Options... options) const;
```

Bellman-Ford法で、負の重みを許す単一始点最短路を求めます。始点から到達できる負閉路を検出し、その負閉路から到達できる頂点も区別します。

負閉路の影響を受ける頂点に有限の最短距離は存在しません。その頂点の `dist` は計算途中の値であり、負の無限大を表す定数には置換しません。

**制約**：有効な始点。負の重みを扱う場合は負の値を表現できる距離型を使い、負閉路がある場合の中間値も表現範囲内に収めること。

**計算量**：O(N(N+M))。最大 N−1 回の緩和と、負閉路の影響の伝播を行います。緩和がなくなれば途中で反復を終了します。

**戻り値**：[BellmanFordResult](#bellman-result)。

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

<a name="floyd_warshall"></a>

### floyd_warshall

```cpp
vector<vector<D>> G.floyd_warshall() const;
```

Floyd-Warshall法で全頂点対最短路を求めます。戻り値 `d[u][v]` は u から v への距離です。多重辺は最小の重みを採用します。未到達は `std::numeric_limits<D>::max()` です。

**制約**：負辺を許しますが、有限の最短距離を結果として利用するには、その頂点対の経路上に負閉路が存在しないことが必要です。

負閉路がある場合は `d[v][v] < 0` となる頂点を用いて検出できます。ただし、負閉路の影響を受ける頂点対への伝播や負の無限大への置換は行いません。

**計算量**：時間 O(N³+M)、空間 O(N²)。

<a name="dag_shortest_path"></a>

### dag_shortest_path

```cpp
graph::ShortestPathResult<D> G.dag_shortest_path(int s, Options... options) const;
```

トポロジカル順に辺を緩和し、DAG上の単一始点最短路を求めます。負辺も使用できます。

**制約**：有向グラフであり、元のグラフ全体がDAGであること。有効な始点。閉路があると `std::domain_error` を送出します。`allow_edge` で閉路の辺を除外しても、元のグラフがDAGでなければ使用できません。

**計算量**：O(N+M)。

**戻り値**：[ShortestPathResult](#shortest-result)。

<a name="search-results"></a>

## 4. 探索結果型とコールバック

<a name="shortest-result"></a>

### ShortestPathResult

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

各配列の長さは N です。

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

距離が確定していない頂点に対する経路復元は空配列を返します。始点自身の `path` は始点のみ、`edge_path` は空配列です。複数の最短路が存在する場合はそのうち一つを返し、辞書順最小の経路を保証するものではありません。

早期終了時は `dist` に未確定の暫定値が残る場合があります。確定済みの距離だけを使うには `reachable` または `settled` を確認してください。早期終了後の `reachable(v) == false` は、v への経路が存在しないことを意味するとは限りません。

<a name="bellman-result"></a>

### BellmanFordResult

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

この結果型の `reachable` は、負閉路の影響を受ける頂点についても `true` を返します。有限の距離かどうかは `finite` で判定します。経路復元は有限の場合に限り実行し、それ以外では空配列を返します。

`has_negative_cycle()` は始点から到達可能な負閉路の有無を返します。計算量は O(N) です。

<a name="callbacks"></a>

### コールバックの指定方法

探索の途中で実行する処理を、タグ付きの関数オブジェクトとして渡します。未指定の通知は何もせず、辺の許可条件は常に真、停止条件は常に偽になります。重みを指定しなければ保存されている辺の重みを使います。

```cpp
auto d = G.dijkstra(s,
    graph::allow_edge([&](const auto& e) {
        return !blocked[e.id];
    }),
    graph::edge_cost([&](const auto& e) {
        return e.cost + penalty[e.id];
    }),
    graph::stop([&](int v, auto dist) {
        return v == t;
    })
);
```

オプションの順序は自由です。同じ種類のオプションを重複指定しないでください。対応していないタグを渡しても呼び出されないため、次の対応表に従って指定してください。

#### BFS・0-1 BFS・Dijkstra法のイベント

表の `E` はグラフの `Edge` 型、`D` は距離型です。

| タグ          | コールバックの型（概念上）        | 呼び出し時点                                              |
| ------------- | --------------------------------- | --------------------------------------------------------- |
| `on_discover` | `void(int v, D d)`                | 始点の登録時、または頂点 v の距離が初めて有限になった直後 |
| `on_settle`   | `void(int v, D d)`                | 頂点 v の距離確定直後                                     |
| `on_edge`     | `void(const E& e)`                | 許可された辺を調べるとき                                  |
| `on_relax`    | `void(const E& e, D old, D next)` | 距離が厳密に改善された直後。old は更新前、next は更新後   |
| `on_tie`      | `void(const E& e, D d)`           | 候補の距離がその時点の既知距離と等しいとき                |
| `on_finish`   | `void(int v)`                     | v から出るすべての辺を処理した後                          |
| `allow_edge`  | `bool(const E& e)`                | 辺を探索対象とするか判定するとき                          |
| `edge_cost`   | `W(const E& e)`                   | 探索で使用する重みを取得するとき。BFSでは使用しない       |
| `stop`        | `bool(int v, D d)`                | 距離確定直後。真なら探索全体を終了                        |

`on_discover` は距離の確定を意味しません。Dijkstra法などでは、発見後に距離が改善される場合があります。`on_tie` も最終的な最短距離に限らず、その時点での暫定距離と等しい場合に呼び出されます。

#### 呼び出し順

1. 重複を除いた始点を登録し、それぞれについて `on_discover` を呼びます。
2. 次の頂点 v の距離を確定し、`on_settle(v, d)` を呼びます。
3. `stop(v, d)` が真なら終了します。この頂点の辺や `on_finish` は処理しません。
4. 各隣接辺について、`allow_edge` が真なら `on_edge` を呼び、重みを得て緩和します。
5. 厳密な改善なら距離・親・親辺を更新し、初回発見の場合は `on_discover`、続いて `on_relax` を呼びます。同距離の候補なら `on_tie` を呼びます。
6. 全隣接辺の処理が終わると `on_finish` を呼びます。

古いキュー要素や確定済み頂点のキュー要素は読み飛ばします。辺は確定した頂点から調べます。

#### Bellman-Ford法・DAG最短路のコールバック

利用できるタグは `allow_edge`、`edge_cost`、`on_relax` です。Bellman-Ford法では緩和の反復や負閉路検出の際に同じ辺の許可条件・重みを複数回取得する場合があります。

**共通の制約**

- 探索中にグラフを変更しないこと。
- 最短路アルゴリズムでは `allow_edge` と `edge_cost` が探索中に変化しないこと。副作用で距離の前提を変更しないようにしてください。
- 通知コールバックから外部の変数を更新することは可能です。コールバックは型を保持したまま渡され、`std::function` による型消去は行いません。
- 無向グラフの辺フィルタで辺そのものを除外したい場合は、方向にかかわらず同じ辺IDについて同じ結果を返してください。

<a name="dfs"></a>

### dfs / dfs_all

```cpp
graph::DFSResult G.dfs(int s, Options... options) const;
graph::DFSResult G.dfs_all(Options... options) const;
```

深さ優先探索を行います。`dfs(s)` は始点 s から探索し、`dfs_all()` は未訪問頂点を頂点番号の昇順に始点として選び、DFS森を構築します。内部では明示的なスタックを使用します。

**制約**：`dfs(s)` の s は有効な頂点番号。

**計算量**：O(N+M)。

**戻り値**

```cpp
struct DFSResult {
    vector<int> parent, parent_edge, preorder, postorder, depth;
    bool complete;
};
```

- `parent[v]`、`parent_edge[v]` はDFS木の親と親辺。根・未訪問頂点では -1。
- `depth[v]` はDFS木の深さ（根は0、未訪問は -1）。
- `preorder` は頂点の発見順、`postorder` は探索完了順です。
- `complete` は停止条件で中断しなければ `true`。

#### DFSのコールバック

| タグ           | コールバックの型         | 呼び出し時点                                       |
| -------------- | ------------------------ | -------------------------------------------------- |
| `on_enter`     | `void(int v, int p)`     | 頂点の初回訪問。根の p は -1                       |
| `on_exit`      | `void(int v, int p)`     | 頂点の探索完了                                     |
| `on_edge`      | `void(const E& e)`       | 許可された隣接辺を調べるとき（無向の親辺も含む）   |
| `on_tree_edge` | `void(const E& e)`       | 未訪問の子に進む直前                               |
| `on_back_edge` | `void(const E& e)`       | 探索中の頂点に向かう辺を調べたとき                 |
| `on_return`    | `void(const E& e)`       | 子の `on_exit` の直後。辺の向きは親 → 子           |
| `allow_edge`   | `bool(const E& e)`       | 辺を探索対象にするか                               |
| `stop`         | `bool(int v, int depth)` | スタックの各フレームの処理前。真なら探索全体を終了 |

無向グラフでは、DFS木の親辺を辺IDで除外してから木辺・後退辺を判定します。そのため、親頂点への別の多重辺は後退辺として扱えます。探索済み頂点への前進辺・横断辺には専用の通知はありません。

例えば、木の部分木サイズを求める処理は次のように書けます。

```cpp
vector<int> sz(N, 1);
T.dfs(0, graph::on_return([&](const auto& e) {
    sz[e.from] += sz[e.to];
}));
```

<a name="graph-algorithms"></a>

## 5. グラフの解析・変換

<a name="connected_components"></a>

### connected_components

```cpp
vector<vector<int>> G.connected_components() const;
```

無向グラフを連結成分に分解します。各内側の配列は1つの連結成分に属する頂点番号の列です。孤立頂点も1つの成分になります。

**制約**：無向グラフ。

**計算量**：O(N+M)。

<a name="is_tree"></a>

### is_tree / validate_tree

```cpp
bool G.is_tree() const;
void G.validate_tree() const;
```

頂点数が1以上、辺数が N−1、全頂点が連結という条件を満たすか判定します。`validate_tree()` は木でなければ `std::invalid_argument` を送出します。

**制約**：無向グラフ。

**計算量**：O(N+M)。

<a name="is_bipartite"></a>

### is_bipartite

```cpp
bool G.is_bipartite() const;
```

頂点を2色に塗り分け、すべての辺の両端を異なる色にできるか判定します。彩色結果は返しません。自己ループが存在すれば偽を返します。

**制約**：無向グラフ。

**計算量**：O(N+M)。

<a name="find_cycle"></a>

### find_cycle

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

<a name="scc"></a>

### scc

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

<a name="condensation"></a>

### condensation

```cpp
DiGraph G.condensation(const graph::SCCResult& s) const;
```

強連結成分ごとに頂点を縮約したDAGを返します。元の辺が異なる成分を結んでいる場合のみ縮約辺を追加し、重複する縮約辺を除去します。戻り値は重みなし有向グラフです。元の辺の重み・IDは引き継ぎません。

**制約**：有向グラフ。s は同じグラフの現在の構造から得た `scc()` の結果であること。

**計算量**：O(N+M log(M+2))。

<a name="topological_sort"></a>

### topological_sort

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

<a name="lowlink"></a>

### lowlink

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

<a name="biconnected_components"></a>

### biconnected_components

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

<a name="two_edge_connected_components"></a>

### two_edge_connected_components

```cpp
vector<vector<int>> G.two_edge_connected_components() const;
```

橋をすべて除去した後の連結成分を返します。各頂点はちょうど1つの成分に属します。

**制約**：無向グラフ。

**計算量**：O(N+M+B log(B+2))。B は橋の数。

<a name="kruskal"></a>

### kruskal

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

<a name="eulerian_trail"></a>

### eulerian_trail

```cpp
optional<graph::TrailResult> G.eulerian_trail(int start = -1) const;
```

全辺をちょうど1回ずつ通るEuler路を構築します。存在しない場合は `nullopt` を返します。頂点を複数回通ることは可能です。

`start = -1` なら始点を自動選択します。始点を明示した場合は、その頂点から出発するEuler路を求めます。成功時は `vertices` と `edge_ids` を通過順に返します（[TrailResult](#find_cycle)）。

辺が0本の場合、頂点が存在すれば1頂点だけの路を返し、頂点も0個なら両方の配列が空になります。

**制約**：start は -1 または有効な頂点番号。

**計算量**：O(N+M)。

<a name="reversed"></a>

### reversed

```cpp
GType G.reversed() const;
```

すべての辺の向きを反転したグラフを返します。重みと辺IDを維持します。

**制約**：有向グラフ。

**計算量**：O(N+M)。

<a name="rooted-tree"></a>

## 6. 根付き木

<a name="rooted"></a>

### rooted

```cpp
graph::RootedTree<GType> G.rooted(int root = 0) const;
```

無向木の根を指定し、親・深さ・部分木サイズ・根からの距離・HLD（Heavy-Light Decomposition、重軽分解）の情報を前計算します。

戻り値は元のグラフのコピーを所有するため、元のグラフの変更や破棄の影響を受けません。頂点番号と辺IDは維持します。

**制約**：有効な無向木であり、root が有効な頂点番号であること。`Tree`、`WTree` のほか、実際に木となっている `Graph`、`WGraph` からも構築できます。木でなければ `std::invalid_argument` を送出します。

**計算量**：時間・空間ともに O(N)。

```cpp
Tree T(N);
cin >> T;

auto R = T.rooted(0);
int a = R.lca(u, v);
```

以下では `R` を根付き木のオブジェクトとします。各頂点番号は有効な範囲にあるものとします。

<a name="rooted-info"></a>

### 基本情報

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

`children` の辺は元の隣接リスト順です。`preorder` と `postorder` もこの順序に従います。`euler_order` は重い子を先に訪問する別の順序です。DPの処理順とHLDの配列位置を混同しないようにしてください。

<a name="lca"></a>

### lca / dist / edge_distance / is_ancestor / on_path

| シグネチャ                            | 戻り値                                    | 計算量   |
| ------------------------------------- | ----------------------------------------- | -------- |
| `int R.lca(int u, int v)`             | u、v の最小共通祖先                       | O(log N) |
| `D R.dist(int u, int v)`              | u–v 間の辺の重みの総和                    | O(log N) |
| `int R.edge_distance(int u, int v)`   | u–v 間の辺数                              | O(log N) |
| `bool R.is_ancestor(int u, int v)`    | u が v の祖先か（u=v を含む）             | O(1)     |
| `bool R.on_path(int u, int v, int x)` | x が u–v 間の経路上にあるか（両端を含む） | O(log N) |

木では任意の2頂点間の単純路が一意です。`dist` はその単純路の重みの総和を返します。重みなしなら `edge_distance` と値が一致します。負の重みを含む木でも単純路の重みを求められます。

<a name="jump"></a>

### kth_ancestor / jump

```cpp
(1) int R.kth_ancestor(int v, long long k) const;
(2) int R.jump(int v, long long k) const;
(3) int R.jump(int u, int v, long long k) const;
```

- (1)、(2)：頂点 v から根に向かって k 本の辺を進んだ頂点。
- (3)：頂点 u から頂点 v へ向かう単純路に沿って k 本の辺を進んだ頂点。

k が0なら出発頂点、指定できる最大値なら到着頂点を返します。負の k や経路長を超える k に対しては -1 を返します。重みの大小は関係ありません。

**計算量**：O(log N)。

<a name="tree-path"></a>

### path / edge_path

```cpp
vector<int> R.path(int u, int v) const;
vector<int> R.edge_path(int u, int v) const;
```

u から v への単純路の頂点列、または辺ID列を返します。u=v の場合は頂点列が `{u}`、辺ID列が空配列になります。

**計算量**：O(log N+L)。L は経路の辺数。

<a name="hld"></a>

### in / out / vertex_at / subtree_interval

```cpp
int R.in(int v) const;
int R.out(int v) const;
int R.vertex_at(int i) const;
pair<int, int> R.subtree_interval(int v) const;
```

HLDでは、各頂点 v を配列上の位置 `in(v)` に対応させます。`vertex_at(i)` は逆変換です。頂点 v を根とする部分木全体は半開区間 `[in(v), out(v))` に一致します。

例えば次の木を頂点0で根付けるとします。

```text
    0
   / \
  1   2
 / \
3   4
```

辺を (0,1)、(0,2)、(1,3)、(1,4) の順に登録した場合、HLD順は `[0, 1, 3, 4, 2]` です。

| 頂点 v | in(v) | out(v) | 対応する部分木区間 |
| ------ | ----: | -----: | ------------------ |
| 0      |     0 |      5 | [0,5)              |
| 1      |     1 |      4 | [1,4)              |
| 2      |     4 |      5 | [4,5)              |
| 3      |     2 |      3 | [2,3)              |
| 4      |     3 |      4 | [3,4)              |

重い子は部分木サイズが最大の子であり、同じサイズの場合は隣接リストで先に現れる子を選びます。

**計算量**：各 O(1)。

### path_segments

```cpp
vector<graph::PathSegment> R.path_segments(
    int u, int v, bool edge_mode = false
) const;

struct PathSegment {
    int l, r;
    bool rev;
};
```

u–v 間の経路をHLD順の半開区間に分解し、u から v へ進む順序で返します。

`rev = false` は区間内を l から r−1 の順に、`rev = true` は r−1 から l の順に処理することを表します。非可換な演算を用いる場合はこの向きを考慮してください。

- `edge_mode = false`：経路上の頂点をすべて含みます。
- `edge_mode = true`：各辺をその子頂点の配列位置で表し、LCAの位置を除外します。u=v の場合は空配列を返します。

**計算量**：O(log N)。返される区間数も O(log N) です。

### for_each_path / for_each_subtree

```cpp
void R.for_each_path(int u, int v, F f, bool edge_mode = false) const;
void R.for_each_subtree(int v, F f, bool edge_mode = false) const;
```

`for_each_path` は `path_segments` の各区間について f を実行します。f は次のいずれかの形式です。

```cpp
void f(int l, int r);
void f(int l, int r, bool rev);
```

両方の形式で呼び出せる場合は3引数形式を使用します。

`for_each_subtree` は部分木区間に対して `f(l, r)` を1回実行します。`edge_mode = true` なら部分木の根に対応する位置を除きます。空区間では実行しません。

**計算量**：コールバックを除いて経路は O(log N)、部分木は O(1)。

**使用例**

```cpp
R.for_each_path(u, v, [&](int l, int r) {
    seg.apply(l, r, x);
});
R.for_each_subtree(v, [&](int l, int r) {
    ans = seg.prod(l, r);
});
```

セグメント木はライブラリに内蔵していません。ACLなどの区間データ構造と組み合わせて使用します。

<a name="virtual_tree"></a>

### virtual_tree

```cpp
graph::VirtualTreeResult<D> R.virtual_tree(vector<int> vs) const;

template<class D>
struct VirtualTreeResult {
    struct Edge {
        int from, to;
        D cost;
    };
    vector<int> vertices;
    vector<Edge> edges;
};
```

指定頂点集合と必要なLCAだけを残した補助木（Virtual Tree）を構築します。指定頂点間の経路に含まれる分岐点を残し、それ以外の経路を1本の辺にまとめます。

`vertices` は補助木の頂点の元の番号で、HLD順に並びます。空でなければ先頭が補助木の根です。各辺は親から子への向きで、`cost` は元の木上の経路の重みの総和です。頂点番号を振り直す処理は行いません。

**制約**：vs の各頂点番号が有効であること。重複や空集合を許します。

**計算量**：O(K log(K+2)+K log N)。K は入力頂点数。重複除去後の指定頂点数が k なら、k が1以上の場合の補助木の頂点数は高々 2k−1 です。

<a name="tree-algorithms"></a>

## 7. 木全体の解析

以下のAPIは `Tree`、`WTree` など、`IsTree = true` の型でのみ利用できます。実際のグラフが有効な木であることが必要です。

<a name="distance_from"></a>

### distance_from

```cpp
vector<D> T.distance_from(int s) const;
```

s から全頂点への単純路の重みの総和を返します。根付き木を作成して距離配列を取得する処理に相当します。負の重みも扱えます。

**制約**：s が有効な頂点番号。

**計算量**：O(N)。

<a name="diameter"></a>

### diameter

```cpp
graph::DiameterResult<D> T.diameter() const;

template<class D>
struct DiameterResult {
    D length;
    int u, v;
    vector<int> path, edge_ids;
};
```

2頂点間の単純路の重みの総和の最大値（木の直径）を求めます。

- `length`：直径の長さ。
- `u, v`：直径を達成する両端点。
- `path, edge_ids`：その経路の頂点列と辺ID列。

最大の経路が複数存在する場合はそのうち一つを返します。頂点が1個の場合や辺の重みがすべて0の場合は、両端点が同一になることがあります。

**制約**：全辺の重みが非負であること。負辺を含む場合は `std::domain_error` を送出します。

**計算量**：O(N)。

<a name="centroids"></a>

### centroids

```cpp
vector<int> T.centroids() const;
```

木の重心をすべて返します。重心とは、その頂点を削除したときに残る各連結成分の頂点数が N/2 以下となる頂点です。重みは考慮しません。

**計算量**：O(N)。戻り値の要素数は1または2です。

<a name="centroid_decomposition"></a>

### centroid_decomposition

```cpp
vector<int> T.centroid_decomposition() const;
```

木を重心で再帰的に分割し、重心木を構築します。戻り値 `p[v]` は重心木における頂点 v の親の頂点番号です。根の親は -1 です。

元の木の隣接関係とは異なるため、元の木の親配列としては使用できません。各段階の重心は頂点数で選択し、辺の重みは考慮しません。

**計算量**：O(N log N)。

<a name="tree-dp"></a>

## 8. 汎用木DP

木DPの探索順はライブラリが管理し、利用者は状態の型と遷移を定義します。

| 解きたい問題                       | API                                           |
| ---------------------------------- | --------------------------------------------- |
| 各部分木の結果を共通演算で集約する | `R.bottom_up_dp(op, e, put_edge, put_vertex)` |
| 子の処理順や遷移全体を自分で決める | `R.bottom_up_dp<T>(transition)`               |
| 親から子に状態を伝える             | `R.top_down_dp(root_value, transition)`       |
| 全頂点を根とした結果を求める       | `R.rerooting_dp(op, e, put_edge, put_vertex)` |

### 共通の状態と演算

4引数のボトムアップDPと全方位木DPは、同じ遷移の定義を使用できます。集約状態の型を S、頂点のDP値の型を V とします。両者は同じ型でも異なる型でも構いません。

```cpp
S op(S a, S b);
S e;                              // 単位元の値
S put_edge(V x, const Edge& edge);
V put_vertex(S x, int v);
```

| 引数         | 意味                                                       |
| ------------ | ---------------------------------------------------------- |
| `op`         | 複数の隣接部分木から得た集約状態を結合する                 |
| `e`          | 空の集約状態を表す単位元。関数ではなく値を渡す             |
| `put_edge`   | 頂点のDP値を、辺を通じて隣の頂点へ伝える集約状態に変換する |
| `put_vertex` | 集約済みの状態に頂点自身の情報を反映して頂点のDP値を作る   |

引数は関数オブジェクトとして渡します。上記の値渡しのシグネチャは概念的なもので、呼び出しに適合する `const&` なども使用できます。S は `e` のコピーや結果の代入に対応する必要があります。V は結果として保持でき、必要な呼び出しと移動に対応する型にしてください。

ある頂点 v の子 c からDP値を受け取る場合、計算は次のようになります。

```text
dp[c] ── put_edge(dp[c], c → v) ──┐
dp[d] ── put_edge(dp[d], d → v) ──┼── op で集約 ── put_vertex(x, v) ── dp[v]
dp[f] ── put_edge(dp[f], f → v) ──┘
                                 e から開始
```

`put_edge` の辺の向きはDPを伝播する方向です。ボトムアップでは子 → 親、全方位木DPの親側からの伝播では親 → 子になります。保存時の向きと異なる場合でも `id` は同じです。

葉では集約対象となる子がいないため、DP値は `put_vertex(e, v)` になります。頂点の初期化を別に定義する必要はありません。

<a name="bottom-up-monoid"></a>

### bottom_up_dp（4引数）

```cpp
vector<V> R.bottom_up_dp(Op op, S e, PutEdge put_edge, PutVertex put_vertex) const;
```

根付き木の各頂点について、その部分木に対するDP値を求めます。

頂点 v を帰りがけ順に処理します。各子 c の計算済みDP値に `put_edge` を適用し、元の隣接リスト順に `op` で集約します。最後に `put_vertex` を適用して v のDP値を確定させます。

**制約**

- 各関数が上記の状態型に適合すること。
- モノイドとして使用する場合、`op` は結合的で、e はその単位元であること。固定順の左畳み込みとしてのみ使う場合は、結合則を持たない演算も記述できます。
- 全方位木DPと遷移定義を共有する場合は、[rerooting_dp の制約](#rerooting_dp)も満たすこと。

**計算量**：O(N)。状態のコピーや各演算の計算量を含める場合はその分を加算します。

**使用例：部分木の頂点重みの総和**

```cpp
auto op = [](long long a, long long b) { return a + b; };
auto put_edge = [](long long x, const auto&) { return x; };
auto put_vertex = [&](long long x, int v) { return x + A[v]; };

auto dp = R.bottom_up_dp(op, 0LL, put_edge, put_vertex);
// dp[v] = 頂点 v の部分木の A の総和
```

<a name="bottom-up-transition"></a>

### bottom_up_dp（1引数）

```cpp
template<class T, class F>
vector<T> R.bottom_up_dp<T>(F transition) const;
```

各頂点のDP値を、子の計算済みDP値全体から任意の関数で求めます。DP型 T は明示的に指定します。

```cpp
// R の内部に定義されている型
template<class T>
struct ChildDP {
    const Edge& edge;
    const T& value;
};

// transition の概念的なシグネチャ
T transition(int v, const vector<ChildDP<T>>& children);
```

`children[i].edge` は親 v から子への辺、`children[i].value` はその子の計算済みDP値への参照です。4引数形式の `put_edge` と異なり、ここで渡される辺は常に親 → 子です。葉の場合は空の配列が渡されます。

子の配列は元の隣接リスト順で与えられますが、その順序で処理する必要はありません。子の情報をまとめて比較する、処理順を変更する、複数の遷移候補を検討する、といった処理を記述できます。

**制約**

- `transition` は頂点 v と子の情報を受け取り、T に構築可能な値を返すこと。
- 子の情報は読み取り専用です。子のDP値を破壊的に変更しないこと。
- `children` とその参照はコールバックの呼び出し中だけ利用すること。
- 結合則・単位元は要求しません。

**計算量**：O(N) の探索・子の参照列の構築に、各頂点の `transition` の計算時間と結果の構築・移動の時間を加えたものです。

**使用例：子のDPを逆順に処理する**

```cpp
auto dp = R.bottom_up_dp<long long>(
    [&](int v, const auto& children) {
        long long x = A[v];
        for (auto it = children.rbegin(); it != children.rend(); ++it) {
            x += it->value;
        }
        return x;
    }
);
```

**使用例：子の状態サイズ順に処理する**

```cpp
auto dp = R.bottom_up_dp<vector<long long>>(
    [&](int v, const auto& children) {
        vector<int> order(children.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) {
            return children[i].value.size() < children[j].value.size();
        });

        vector<long long> res{0, A[v]};
        for (int i : order) {
            const auto& child = children[i].value;
            // 頂点をちょうど k 個選ぶ最大重み：max-plus 畳み込み
            vector<long long> next(res.size() + child.size() - 1,
                                   numeric_limits<long long>::lowest());
            for (size_t a = 0; a < res.size(); ++a) {
                for (size_t b = 0; b < child.size(); ++b) {
                    next[a+b] = max(next[a+b], res[a] + child[b]);
                }
            }
            res = move(next);
        }
        return res;
    }
);
// dp[v][k] = v の部分木からちょうど k 頂点選ぶ最大重み
```

この例では任意の頂点集合を選ぶため、DP配列に含まれる個数はすべて実現可能です。選択に制約を追加する場合は、到達不能状態の処理と加算時のオーバーフロー対策が必要になります。

<a name="top_down_dp"></a>

### top_down_dp

```cpp
template<class T, class F>
vector<T> R.top_down_dp(T root_value, F transition) const;
```

根のDP値を `root_value` とし、親から子へ行きがけ順に状態を伝播します。

```cpp
T transition(const T& parent_value, const Edge& edge);
```

辺の向きは親 → 子です。根については `transition` を呼びません。

**計算量**：O(N)。遷移や状態の構築・移動の時間が定数でない場合は加算します。

**使用例：根からの距離**

```cpp
auto dp = R.top_down_dp(0LL, [](long long x, const auto& e) {
    return x + e.cost;
});
```

<a name="rerooting_dp"></a>

### rerooting_dp

```cpp
vector<V> R.rerooting_dp(Op op, S e, PutEdge put_edge, PutVertex put_vertex) const;
vector<V> T.rerooting_dp(Op op, S e, PutEdge put_edge, PutVertex put_vertex) const;
```

全方位木DPを行います。各頂点 v について、木全体を v で根付けた場合の根のDP値を返します。

通常のボトムアップDPをすべての根について実行するのではなく、各辺の両方向についてDPを計算し、各頂点の隣接部分木の情報を再利用します。累積集約により、特定の隣接部分木だけを除いた状態も効率よく求めます。

T に対する呼び出しは `T.rooted(0).rerooting_dp(...)` に相当します。R に対する呼び出しでは前計算済みの根付き木を利用します。

**制約**

- 集約演算 `op` は結合則を満たすこと。
- e は左右の単位元であること。
- `put_edge`、`put_vertex` は与えられた状態と辺・頂点に基づいて結果を定義し、同じ入力には同じ値を返すこと。
- 集約状態 S はコピー・代入可能であり、頂点状態 V は結果として保持できること。
- `op` の可換性は不要です。元の隣接リスト順を維持します。

**計算量**：時間・空間ともに O(N)。各演算・状態コピーのコストが定数である場合の計算量です。

同じ遷移を使う場合、全方位木DPの答え `ans[v]` は、頂点 v を根にして行った4引数のボトムアップDPの `dp[v]` と一致します。

**使用例：各頂点から最遠の頂点までの距離**

```cpp
auto op = [](long long a, long long b) { return max(a, b); };
auto put_edge = [](long long x, const auto& e) {
    return x + e.cost;
};
auto put_vertex = [](long long x, int) { return x; };

auto ans = T.rerooting_dp(op, 0LL, put_edge, put_vertex);
```

全辺の重みが非負で、頂点自身も候補に含める場合の例です。

**使用例：各頂点から全頂点への距離の総和**

集約状態に距離の総和と頂点数を持たせます。ある隣接部分木から辺を1本渡ると、その部分木のすべての頂点への距離に辺の重みが加算されます。

```cpp
struct S {
    long long sum;
    long long size;
};

auto op = [](S a, S b) -> S {
    return {a.sum + b.sum, a.size + b.size};
};

auto put_edge = [](S x, const auto& e) -> S {
    return {x.sum + x.size * e.cost, x.size};
};

auto put_vertex = [](S x, int v) -> S {
    return {x.sum, x.size + 1};
};

auto ans = T.rerooting_dp(op, S{0, 0}, put_edge, put_vertex);
// ans[v].sum = v から全頂点への距離の総和
```

<a name="examples"></a>

## 9. 使用例

最初の例を除き、必要な頂点数・辺数などは入力済みで、標準ライブラリの名前は `using namespace std;` で省略できるものとします。

### 最短経路数を求める

重みがすべて正の有向グラフに対して、始点 s から各頂点への最短経路数を数えます。

```cpp
WDiGraph G(N, M);
cin >> G;

const long long MOD = 998244353;
vector<long long> cnt(N);
cnt[s] = 1;

auto d = G.dijkstra(s,
    graph::on_relax([&](const auto& e, auto old, auto next) {
        cnt[e.to] = cnt[e.from];
    }),
    graph::on_tie([&](const auto& e, auto dist) {
        cnt[e.to] = (cnt[e.to] + cnt[e.from]) % MOD;
    })
);
```

重みが正なら、最短路上で距離が厳密に増加するため、Dijkstra法の距離確定順に経路数を集約できます。重み0の辺がある場合は、同距離の頂点間の依存関係に対処する必要があります。

### 一部の辺を除外して探索する

辺IDを利用すれば、グラフを作り直さずに探索対象を変更できます。

```cpp
vector<bool> blocked(G.m(), false);
blocked[removed_edge_id] = true;

auto d = G.bfs(s,
    graph::allow_edge([&](const auto& e) {
        return !blocked[e.id];
    })
);
```

### 部分木DPと全方位木DPの切り替え

木の各頂点が重み A[v] を持つとします。次の遷移は、ボトムアップDPでも全方位木DPでも共通して使用できます。

```cpp
Tree T(N);
cin >> T;
auto R = T.rooted(0);

auto op = [](long long a, long long b) { return a + b; };
auto put_edge = [](long long x, const auto&) { return x; };
auto put_vertex = [&](long long x, int v) { return x + A[v]; };

auto sub = R.bottom_up_dp(op, 0LL, put_edge, put_vertex);
auto all = R.rerooting_dp(op, 0LL, put_edge, put_vertex);
```

`sub[v]` は根0の部分木の重みの総和、`all[v]` は木全体の重みの総和です。この例は全方位木DPの結果が根によらない場合ですが、遷移を変更すれば距離の総和なども計算できます。

### HLDとACLのsegtreeによる経路和

頂点の値をHLD順に並べ替え、経路を区間に分解します。この例のみACLの `<atcoder/segtree>` が必要です。

```cpp
#include <atcoder/segtree>
long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }
```

```cpp
auto R = T.rooted(0);
vector<long long> values(N);
for (int v = 0; v < N; ++v) values[R.in(v)] = A[v];

atcoder::segtree<long long, op, e> seg(values);

// 頂点 v の値を x に変更
seg.set(R.in(v), x);

// u-v 間の経路和
long long ans = 0;
R.for_each_path(u, v, [&](int l, int r) {
    ans += seg.prod(l, r);
});

// 頂点 v の部分木の和
auto [l, r] = R.subtree_interval(v);
long long subtree_sum = seg.prod(l, r);
```

経路和は O(log² N)、点更新と部分木和は O(log N) です。和は可換なので区間の方向を無視できます。行列積などの非可換演算の場合は、逆順に集約するデータ構造も用意し、3引数コールバックで `rev` を参照します。

<a name="migration"></a>

## 10. 旧APIからの移行・テスト

旧 `RootedTree.hpp`、`StaticRootedTree.hpp`、`Rerooting.hpp` は廃止しました。新規コードでは `Graph.hpp` を使用してください。`ImplicitDijkstra.hpp` は暗黙グラフ・状態空間探索用として独立しています。

| 旧API                                             | 新API                                                                   |
| ------------------------------------------------- | ----------------------------------------------------------------------- |
| `StaticRootedTree<Cost>(...)`                     | `Tree` / `WTree` または `BasicGraph<false, Cost, true>` から `rooted()` |
| `basic_init()` / `doubling_init()` / `all_init()` | `rooted()` による共通前計算                                             |
| `get_dist(u, v)`                                  | `R.dist(u, v)`                                                          |
| `get_path(u, v)`                                  | `R.path(u, v)` または `R.edge_path(u, v)`                               |
| `get_diameter()`                                  | `T.diameter()`                                                          |
| `get_interval(v)`                                 | `R.subtree_interval(v)`                                                 |
| `bottom_up_dp(init, merge)`                       | `R.bottom_up_dp<T>(transition)` または4引数形式                         |
| `rerooting(op, e, put_edge, put_vertex)`          | `R.rerooting_dp(op, e, put_edge, put_vertex)`                           |
| 辺の `w` / `idx`                                  | `cost` / `id`                                                           |

辺リストから構築する場合、旧APIの既定の1-indexed入力とは異なり、新APIは0-indexedです。また、公開配列の代わりにアクセサを使用します。HLD順と旧Euler Tourの頂点順が一致するとは限りません。

### テスト

リポジトリのルートで次を実行します。

```sh
g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=undefined C++/tests/graph_test.cpp -o /tmp/graph_test
/tmp/graph_test
```

Clangでも同様に実行できます。[回帰テスト](../../tests/graph_test.cpp) には最短路、SCC、LowLink、根付き木のクエリ、HLD、木DPなどのテストが含まれています。

### 参考

ドキュメントの構成は [AC Library の日本語ドキュメント](https://atcoder.github.io/ac-library/production/document_ja/index.html) を参考にしています。Graph LibraryのAPIや制約は本リポジトリ固有のものです。
