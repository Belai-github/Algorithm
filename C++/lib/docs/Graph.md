# Graph Library

グラフ・木の構築、探索、最短路、連結性の解析、木上の経路クエリ、木DPを扱うライブラリです。

## インクルード

```cpp
#include "Graph.hpp"
```

C++20以降で使用します。標準ライブラリのみで動作します。

## 基本的な使い方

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

## 型の選択

次の型エイリアスを使用します。いずれもグローバル名前空間に定義されています。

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

## APIリファレンス

| 分類 | 主なAPI |
| --- | --- |
| [構築・辺の操作](graph/construction.md) | コンストラクタ、`operator>>`、`add_edge`、辺・隣接リスト |
| [最短路](graph/shortest_path.md) | `bfs`、`zero_one_bfs`、`dijkstra`、`bellman_ford`、`floyd_warshall`、`dag_shortest_path` |
| [探索結果型](graph/search_result.md) | `ShortestPathResult`、`BellmanFordResult` |
| [探索・コールバック](graph/traversal.md) | `dfs`、`dfs_all`、探索イベント・条件 |
| [グラフの解析・変換](graph/analysis.md) | 連結成分、閉路、SCC、LowLink、最小全域森、Euler路、トポロジカル順 |
| [根付き木](graph/rooted_tree.md) | `rooted`、`lca`、`dist`、`jump`、経路復元 |
| [Euler Tour・HLD・補助木](graph/hld.md) | `in`、`out`、`subtree_interval`、`path_segments`、`virtual_tree` |
| [木全体の解析](graph/tree_analysis.md) | `distance_from`、`diameter`、`centroids`、`centroid_decomposition` |
| [木DP](graph/tree_dp.md) | `bottom_up_dp`、`top_down_dp`、`rerooting_dp` |
| [使用例](graph/examples.md) | 最短経路数、辺の除外、木DP、ACLとの連携 |
| [テスト](graph/testing.md) | 回帰テスト・参考資料 |

## 共通仕様

### 添字・入力

- N は頂点数、M は登録辺数。頂点番号は 0 以上 N 未満、辺IDは 0 以上 M 未満です。
- ストリーム入力の頂点番号は既定で 1-indexed。`graph::zero_based` を指定すると 0-indexed になります。メンバ関数、辺リストによる構築、戻り値は 0-indexed です。
- 区間は半開区間 `[l, r)` で表します。
- 一般グラフは、各APIの制約内で多重辺・自己ループ・非連結グラフを扱えます。
- 頂点数、辺数、添字は `int` の範囲内です。

### 型の定義

```cpp
template<bool Directed = false, class Cost = void, bool IsTree = false>
using BasicGraph = graph::BasicGraph<Directed, Cost, IsTree>;
```

- `Directed`：有向グラフなら `true`、無向グラフなら `false`。
- `Cost`：辺の重みの型。重みなしの場合は `void`。
- `IsTree`：無向木を扱う場合は `true`。木専用のAPIが利用可能になります。
- `Cost` は `void` または `bool` 以外の算術型です。
- `IsTree = true` の場合は `Directed = false` とします。木専用APIを呼ぶ時点で、辺集合は連結かつ非巡回であることが必要です。

### シグネチャの表記

| 表記 | 意味 |
| --- | --- |
| `GType` | グラフ型を表す説明用の型名（ライブラリで定義する型エイリアスではない）。`Graph`、`WGraph` などに対応 |
| `G` | グラフ型のオブジェクト |
| `T` | 木専用型（`Tree`、`WTree` など）のオブジェクト |
| `R` | `G.rooted()` が返す根付き木 |
| `C` | 保存される辺の重みの型 |
| `D` | 距離・重みの集約結果の型 |
| `Options...` | [タグ付きコールバック](graph/traversal.md#コールバックの指定方法) |

各APIの宣言はクラス内での記述形式を用い、戻り値の `auto` は推論される型に置き換えて示す場合があります。表や使用例では上記のオブジェクト名を用います。標準ライブラリの型名は `std::` を省略し、結果型とコールバックは `graph::` 名前空間にあります。

### 重み型と距離型

| 型・定数               | 内容                                          |
| ---------------------- | --------------------------------------------- |
| `GType::cost_type`     | `Cost = void` なら `int`、それ以外なら `Cost` |
| `GType::distance_type` | `std::common_type_t<cost_type, long long>`    |
| `GType::directed`      | 有向グラフか                                  |
| `GType::weighted`      | 重み付きグラフか                              |
| `GType::is_tree_type`  | 木専用の型か                                  |

BFSの距離型は常に `int` です。0-1 BFS、Dijkstra法、Bellman-Ford法、DAG最短路では、実際に使用する重み型と `long long` の共通型を距離型とします。重みをコールバックで変更した場合は、その戻り値の型が基準になります。

### 数値の制約

未到達の距離は `std::numeric_limits<D>::max()` で表します。有限の距離、重みの総和、途中の加減算を距離型の表現範囲内に収め、未到達を表す値との衝突を避けます。符号なしの型で負の重みや減算を扱う場合は表現範囲に注意してください。オーバーフローの検出はAPIごとに異なります。

### 計算量

辺の重みの演算、コールバック、DP状態のコピー・ムーブを定数時間とした計算量です。これらの操作にかかる時間が定数でない場合は加算します。

リポジトリのルートからコンパイルする場合は `-I 'C++/lib'` を指定します。
