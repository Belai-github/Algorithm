# 探索・コールバック

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

## コールバックの指定方法

探索の途中で実行する処理を、タグ付きの関数オブジェクトとして渡します。

| オプション | 既定の動作 |
| --- | --- |
| 通知コールバック | 処理なし |
| `allow_edge` | すべての辺を許可 |
| `edge_cost` | 保存された辺の重み |
| `stop` | 探索を最後まで続ける |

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

### BFS・0-1 BFS・Dijkstra法のイベント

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

`on_discover` と `on_tie` は暫定距離に対する通知です。確定距離を利用する処理は `on_settle` で行います。

### 呼び出し順

1. 重複を除いた始点を登録し、それぞれについて `on_discover` を呼びます。
2. 次の頂点 v の距離を確定し、`on_settle(v, d)` を呼びます。
3. `stop(v, d)` が真なら終了します。この頂点の辺や `on_finish` は処理しません。
4. 各隣接辺について、`allow_edge` が真なら `on_edge` を呼び、重みを得て緩和します。
5. 厳密な改善なら距離・親・親辺を更新し、初回発見の場合は `on_discover`、続いて `on_relax` を呼びます。同距離の候補なら `on_tie` を呼びます。
6. 全隣接辺の処理が終わると `on_finish` を呼びます。

古いキュー要素や確定済み頂点のキュー要素は読み飛ばします。辺は確定した頂点から調べます。

### Bellman-Ford法・DAG最短路のコールバック

利用できるタグは `allow_edge`、`edge_cost`、`on_relax` です。Bellman-Ford法では緩和の反復や負閉路検出の際に同じ辺の許可条件・重みを複数回取得する場合があります。

**共通の制約**

- 探索中にグラフを変更しないこと。
- 最短路アルゴリズムでは `allow_edge` と `edge_cost` が探索中に変化しないこと。副作用で距離の前提を変更しないようにしてください。
- 通知コールバックから外部変数を更新できます。関数オブジェクトの型はテンプレート引数として保持されます。
- 無向グラフの辺フィルタで辺そのものを除外したい場合は、方向にかかわらず同じ辺IDについて同じ結果を返してください。

## dfs / dfs_all

```cpp
template<class... O>
graph::DFSResult dfs(int s, O... options) const;
graph::DFSResult dfs_all(Options... options) const;
```

深さ優先探索を行います。`dfs(s)` は始点 s から探索し、`dfs_all()` は未訪問頂点を頂点番号の昇順に始点として選び、DFS森を構築します。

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

### DFSのコールバック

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
