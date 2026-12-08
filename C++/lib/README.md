# C++ ライブラリ

各仕様書に、インクルード方法、API、入力の制約、計算量を記載しています。単一ヘッダの仕様書は `docs/` に、複数ヘッダで構成するライブラリの仕様書は各ディレクトリの `README.md` にあります。構成は [AC Library の日本語ドキュメント](https://atcoder.github.io/ac-library/production/document_ja/) を参考にしています。

## グラフ・文字列

| ヘッダ | 用途 | 仕様書 |
| --- | --- | --- |
| `Graph.hpp` | グラフ・木の構築、探索、構造解析、木上のクエリ | [Graph](graph/README.md) |
| `ImplicitDijkstra.hpp` | 遷移関数で定義した状態空間の最短路 | [ImplicitDijkstra](docs/ImplicitDijkstra.md) |
| `exdsu.hpp` | 成分の集約とポテンシャル差付き Union-Find | [exdsu](docs/exdsu.md) |
| `Aho_Corasick.hpp` | 複数パターンの文字列検索 | [Aho_Corasick](docs/Aho_Corasick.md) |

## データ構造・区間クエリ

| ヘッダ | 用途 | 仕様書 |
| --- | --- | --- |
| `CumSum2D.hpp` | 二次元累積和 | [CumSum2D](docs/CumSum2D.md) |
| `HilbertOrder.hpp` | 二次元座標のヒルベルト順 | [HilbertOrder](docs/HilbertOrder.md) |
| `IntervalSet.hpp` | 値付き区間の代入・削除・検索 | [IntervalSet](docs/IntervalSet.md) |
| `Mo's_Algorithm.hpp` | 区間クエリのオフライン処理 | [Mo's Algorithm](docs/Mo%27s_Algorithm.md) |
| `OrderStatisticTree.hpp` | 順位を取得できる集合と多重集合 | [OrderStatisticTree](docs/OrderStatisticTree.md) |
| `compress.hpp` | 座標圧縮 | [compress](docs/compress.md) |
| `segtreebeats.hpp` | 区間更新と集約を扱う Segment Tree Beats | [segtree_beats](docs/segtreebeats.md) |
| `sparse_table.hpp` | 更新のない配列の区間集約 | [sparse_table](docs/sparse_table.md) |
| `typical_nodes.hpp` | セグメント木に渡す集約型と更新型のコード片 | [typical_nodes](docs/typical_nodes.md) |

## 数学・探索

| ヘッダ | 用途 | 仕様書 |
| --- | --- | --- |
| `Euclid.hpp` | 最大公約数と最小公倍数 | [Euclid](docs/Euclid.md) |
| `FPS.hpp` | 形式的冪級数と多項式演算 | [FPS](docs/FPS.md) |
| `Meguru_method.hpp` | 整数・実数の二分探索 | [Meguru_method](docs/Meguru_method.md) |
| `Sieve_of_Eratosthenes.hpp` | 素数判定表 | [Sieve_of_Eratosthenes](docs/Sieve_of_Eratosthenes.md) |
| `SmallestPrimeFactor.hpp` | 前計算付きの素因数分解 | [SmallestPrimeFactor](docs/SmallestPrimeFactor.md) |
| `arbitrary_mod_convolution.hpp` | 任意法での畳み込み（現行ヘッダはコンパイル不可） | [arbitrary_mod_convolution](docs/arbitrary_mod_convolution.md) |
| `divisors.hpp` | 約数列挙 | [divisors](docs/divisors.md) |
| `factorial.hpp` | 階乗・逆階乗の前計算と二項係数 | [factorial](docs/factorial.md) |
| `isqrt.hpp` | 切り下げ整数平方根 | [isqrt](docs/isqrt.md) |
| `mod_pow.hpp` | 累乗の剰余 | [mod_pow](docs/mod_pow.md) |
| `prime_factors.hpp` | 試し割りによる素因数分解 | [prime_factors](docs/prime_factors.md) |

## 共通テンプレート

型エイリアス、定数、入出力、組の演算、補助関数、マクロは [共通テンプレートの仕様書](template/README.md) を参照してください。
