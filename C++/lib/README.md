# C++ ライブラリ

競技プログラミング用の C++ ライブラリです。用途からライブラリを選ぶ場合は以下の一覧、関数名や型名から調べる場合は [API索引](API.md) を参照してください。

<a id="グラフ文字列"></a>

## グラフ・木

| ライブラリ | 用途 |
| --- | --- |
| [Graph](docs/Graph.md) | グラフ・木の構築、最短路、構造解析、木上のクエリ |
| [ImplicitDijkstra](docs/ImplicitDijkstra.md) | 遷移関数で定義した状態空間の最短路 |
| [exdsu](docs/exdsu.md) | 成分集約・ポテンシャル付き Union-Find |

## データ構造・区間クエリ

| ライブラリ | 用途 |
| --- | --- |
| [CumSum2D](docs/CumSum2D.md) | 二次元累積和 |
| [IntervalSet](docs/IntervalSet.md) | 値付き区間の代入・削除・検索 |
| [OrderStatisticTree](docs/OrderStatisticTree.md) | 順位付き集合・多重集合 |
| [compress](docs/compress.md) | 座標圧縮 |
| [segtree_beats](docs/segtreebeats.md) | 区間更新・区間集約（Segment Tree Beats） |
| [sparse_table](docs/sparse_table.md) | 静的な配列の区間集約 |
| [typical_nodes](docs/typical_nodes.md) | セグメント木の集約型・更新型 |
| [Mo's Algorithm](docs/Mo%27s_Algorithm.md) | 区間クエリのオフライン処理 |
| [HilbertOrder](docs/HilbertOrder.md) | 格子点のヒルベルト順 |

## 文字列

| ライブラリ | 用途 |
| --- | --- |
| [Aho_Corasick](docs/Aho_Corasick.md) | 複数パターンの文字列検索 |

<a id="数学探索"></a>

## 数論

| ライブラリ | 用途 |
| --- | --- |
| [Euclid](docs/Euclid.md) | 最大公約数・最小公倍数 |
| [Sieve_of_Eratosthenes](docs/Sieve_of_Eratosthenes.md) | 素数判定表 |
| [SmallestPrimeFactor](docs/SmallestPrimeFactor.md) | 前計算付き素因数分解 |
| [prime_factors](docs/prime_factors.md) | 試し割りによる素因数分解 |
| [divisors](docs/divisors.md) | 約数列挙 |
| [factorial](docs/factorial.md) | 階乗・逆階乗・二項係数 |
| [isqrt](docs/isqrt.md) | 整数平方根 |
| [mod_pow](docs/mod_pow.md) | 累乗の剰余 |

## 多項式・形式的冪級数

| ライブラリ | 用途 |
| --- | --- |
| [FPS](docs/FPS.md) | 形式的冪級数・多項式演算 |
| [arbitrary_mod_convolution](docs/arbitrary_mod_convolution.md) | 任意法での畳み込み |

## 探索

| ライブラリ | 用途 |
| --- | --- |
| [Meguru_method](docs/Meguru_method.md) | 整数・実数の二分探索 |

## 共通テンプレート

[共通テンプレートの仕様書](template/README.md)：型エイリアス、定数、入出力、組の演算、補助関数、マクロ。

## テスト

[自動テストの実行方法](tests/README.md)
