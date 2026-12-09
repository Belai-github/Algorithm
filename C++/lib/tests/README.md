# 自動テスト

全24ライブラリの専用テストと共通テンプレート・ACLの統合テストを実行します。テストは実装ごとに独立したC++ファイルに分けています。

## 実行方法

Python 3、GCCまたはClang、AC Library v1.5.1（コミット d8ca7f26686f6c78d15d13ca438ea866526e87fb）を用意します。リポジトリのルートで実行します。

```sh
python3 'C++/lib/tests/run.py' --acl /path/to/ac-library
python3 'C++/lib/tests/run.py' --acl /path/to/ac-library --cxx clang++
python3 'C++/lib/tests/run.py' --acl /path/to/ac-library fps_test
```

C++20、UBSan（未定義動作検出時は失敗）、テスト入力には固定乱数シードを使います。Moの内部の処理順は実行ごとに変わる場合があります。失敗時は該当するテスト名と検査箇所が表示されます。新規テストは試行番号や操作も出力します。

## 検証内容

| テスト | 比較対象 |
| --- | --- |
| [Graph](graph_test.cpp) | 既存の回帰・ランダムテスト、大規模パス |
| [FPS](fps_test.cpp) | 素朴な係数演算、級数の漸化式、多項式除算、点評価 |
| [任意mod畳み込み](arbitrary_mod_convolution_test.cpp) | 二重ループの畳み込み、複数の法 |
| [IntervalSet](interval_set_test.cpp) | 各座標の被覆・値・コールバックの差分 |
| [exdsu](exdsu_test.cpp) | 連結成分の直接管理、集約・ポテンシャル |
| [OrderStatisticTree](order_statistic_tree_test.cpp) | set、multisetによる順位と個数の計算 |
| [Segment Tree Beats](segtreebeats_test.cpp) | 配列の直接更新、集約値と区間探索 |
| [typical_nodes](typical_nodes_test.cpp) | 各集約型の直接集計 |
| [Aho-Corasick](aho_corasick_test.cpp) | 全パターンの直接検索、重複と通知順 |
| [ImplicitDijkstra](implicit_dijkstra_test.cpp) | 全点対最短路、列挙件数、状態の組 |
| [Mo](mo_test.cpp) | 区間和、左右別コールバックと現在区間 |
| [sparse_table](sparse_table_test.cpp) | 区間最小値・最大公約数 |
| [CumSum2D](cum_sum_2d_test.cpp) | 矩形の直接集計 |
| [Meguru_method](meguru_method_test.cpp) | 整数・実数の境界探索 |
| [Euclid](euclid_test.cpp) | 標準ライブラリの gcd・lcm |
| [HilbertOrder](hilbert_order_test.cpp) | 全格子点の順位と隣接性 |
| [Sieve_of_Eratosthenes](sieve_of_eratosthenes_test.cpp) | 試し割り、既知の素数個数 |
| [SmallestPrimeFactor](smallest_prime_factor_test.cpp) | 最小素因数、再構築 |
| [compress](compress_test.cpp) | set による順位計算 |
| [divisors](divisors_test.cpp) | 約数の総当たり、完全平方数 |
| [factorial](factorial_test.cpp) | Pascalの漸化式、再前計算 |
| [isqrt](isqrt_test.cpp) | 平方根の定義、64ビット境界値 |
| [mod_pow](mod_pow_test.cpp) | 素朴な累乗、64ビット境界値 |
| [prime_factors](prime_factors_test.cpp) | 素因数の素数性、積による復元 |
| [統合テスト](integration_test.cpp) | 実際のPCH・共通テンプレート・ACL・各ライブラリの共存 |
| [動的modint](integration_dynamic_test.cpp) | 動的modintを選んだ場合の統合（FPSを除く） |

typical_nodes は型定義と選択式の構築例を含むため、テスト時は6個の構築例の宣言だけを除去して型を読み込みます。元のヘッダは変更しません。

GitHub Actions の C++ library tests がライブラリやテストの変更時に GCC・Clang で自動実行されます。ドキュメント公開用CIは別に管理します。

## 統合テストとバンドル

通常の統合テストでは、共通テンプレートと複数ライブラリを一つの翻訳単位で読み込み、各機能を呼び出します。動的modint構成では静的modintを前提とするFPSを除きます。

```sh
python3 -m pip install 'online-judge-verify-helper==5.6.0' 'setuptools<81'
python3 'C++/lib/tests/run.py' --acl /path/to/ac-library --bundle integration_test
```

oj-bundleで統合テストを単一のC++ソースへ展開し、自作ライブラリのインクルードパスを与えずにコンパイル・実行します。ACLの山括弧形式のインクルードはoj-bundleが保持するため、ジャッジ環境と同様にACLのインクルードパスだけを指定します。CIでは4分割したテストとバンドル検証をGCC・Clangで実行します。
