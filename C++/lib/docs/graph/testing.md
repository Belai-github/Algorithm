# テスト

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

リポジトリのルートで次を実行します。

```sh
g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=undefined 'C++/lib/tests/graph_test.cpp' -o /tmp/graph_test
/tmp/graph_test
```

Clangでも同様に実行できます。[回帰テスト](../../tests/graph_test.cpp) には最短路、SCC、LowLink、根付き木のクエリ、HLD、木DPなどのテストが含まれています。

## 参考

ドキュメントの構成は [AC Library の日本語ドキュメント](https://atcoder.github.io/ac-library/production/document_ja/index.html) を参考にしています。
