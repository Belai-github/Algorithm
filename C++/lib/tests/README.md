# 自動テスト

Graphおよび高優先度のライブラリ7本を検証します。テストは実装ごとに独立したC++ファイルに分けています。

## 実行方法

Python 3、GCCまたはClang、AC Library v1.5.1（コミット d8ca7f26686f6c78d15d13ca438ea866526e87fb）を用意します。リポジトリのルートで実行します。

```sh
python3 'C++/lib/tests/run.py' --acl /path/to/ac-library
python3 'C++/lib/tests/run.py' --acl /path/to/ac-library --cxx clang++
python3 'C++/lib/tests/run.py' --acl /path/to/ac-library fps_test
```

C++20、UBSan（未定義動作検出時は失敗）、固定乱数シードを使います。失敗時は該当するテスト名と検査箇所が表示されます。新規テストは試行番号や操作も出力します。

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

typical_nodes は型定義と選択式の構築例を含むため、テスト時は6個の構築例の宣言だけを除去して型を読み込みます。元のヘッダは変更しません。

GitHub Actions の C++ library tests がライブラリやテストの変更時に GCC・Clang で自動実行されます。ドキュメント公開用CIは別に管理します。
