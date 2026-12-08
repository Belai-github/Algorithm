# OrderStatisticTree

要素を比較順に管理し、順位から要素を取得できる集合・多重集合です。

| 型 | 等価な要素の扱い |
| --- | --- |
| `indexed_set` | 1個だけ保持 |
| `indexed_multiset` | 重複を保持（挿入順） |

## インクルード

```cpp
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include "OrderStatisticTree.hpp"
```

GNU libstdc++ の PBDS を使用します。

## 基本的な使い方

```cpp
indexed_multiset<int> ms(std::vector<int>{5, 2, 5});
// 比較順: 2, 5, 5
assert(ms[0] == 2);
assert(ms.rank(5) == 1);
assert(ms.count(5) == 2);
```

## 共通仕様

- `indexed_set<T, Comp>`、`indexed_multiset<T, Comp>` の Comp は狭義弱順序を定める比較型です。既定値は `std::less<T>`。
- 順位は0始まり。以下の「前」は Comp が定める順序での前です。多重集合では重複も1個ずつ数えます。
- N は現在の要素数。計算量は値の比較とコピーを定数時間とします。
- 順位や個数を int で返す API では結果が int の範囲内であること。

## コンストラクタ

```cpp
indexed_set();
indexed_set(const std::vector<T>& vec);
indexed_multiset();
indexed_multiset(const std::vector<T>& vec);
```

引数なしでは空の集合を作ります。配列から構築すると、各要素を配列の順で挿入します。`indexed_set` では比較上等価な要素のうち最初の要素を保持します。空集合の構築は O(1)、長さ `n` の配列からの構築は O(n log(n + 2)) です。

## 共通の操作

| シグネチャ | 結果 | 計算量 |
| --- | --- | --- |
| `const T& kth(int k) const`、`const T& operator[](int k) const` | 順位 `k` の要素への参照。`k < 0` または `k >= N` なら `std::out_of_range` | O(log(N + 2)) |
| `int rank(const T& x) const` | `x` より前にある要素数。`x` が存在しない場合も使用可 | O(log(N + 2)) |
| `size()`、`empty()` | 要素数、空かどうか | O(1) |
| `void clear()` | 全要素を削除 | O(N + 1) |

**参照の有効期間**：kth と operator[] が返す参照は、対応する要素の削除時に無効になります。

## indexed_set

`bool contains(const T& x) const` は、`x` と比較上等価な要素があれば `true` を返します。計算量は O(log(N + 2)) です。

元の PBDS の木を公開継承しているため、`insert(x)`、`erase(x)`、`find(x)` などを使えます。これらのキー指定操作は O(log(N + 2)) です。`begin()` から `end()` まで走査すると、比較順に全要素を列挙できます。

PBDS の `find_by_order(k)` は順位 `k` のイテレータを返し、範囲外では `end()` を返します。`order_of_key(x)` は `x` より前にある要素数を PBDS のサイズ型で返します。どちらも O(log(N + 2)) です。

## indexed_multiset

| シグネチャ | 結果 | 計算量 |
| --- | --- | --- |
| `void insert(const T& x)` | `x` を 1 個追加 | O(log(N + 2)) |
| `bool erase_one(const T& x)` | `x` を 1 個削除し、削除できたかを返す | O(log(N + 2)) |
| `int erase_all(const T& x)` | `x` をすべて削除し、削除した個数 `k` を返す | O((k + 1) log(N + 2)) |
| `int rank_upper(const T& x) const` | `x` より前にある要素と `x` と等価な要素の合計数 | O(log(N + 2)) |
| `int count(const T& x) const` | `x` と比較上等価な要素数 | O(log(N + 2)) |
| `int count(const T& l, const T& r) const` | `rank(r) - rank(l)`。`l` から `r` の直前までの要素数 | O(log(N + 2)) |

**制約**

- erase_one、erase_all を使う場合、`!=` の結果が Comp の等価性と一致すること。比較上等価な要素の先頭を削除対象とします。
- count(l, r) の r は l 以降（比較順）。
- clear までの挿入回数は int の範囲内。コピー時は挿入回数も引き継ぎます。

## 使用例

```cpp
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include "OrderStatisticTree.hpp"

int main() {
    indexed_set<int> s(std::vector<int>{5, 2, 5});
    assert(s.size() == 2 && s.kth(1) == 5);

    indexed_multiset<int> ms(std::vector<int>{5, 2, 5});
    assert(ms.rank(5) == 1);
    assert(ms.rank_upper(5) == 3);
    assert(ms[2] == 5);
    assert(ms.erase_one(5));
    assert(ms.count(5) == 1);
}
```
