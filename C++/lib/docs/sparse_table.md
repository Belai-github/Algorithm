# sparse_table

固定された配列の区間最小値、最大値、最大公約数などを O(1) で求めます。

## インクルード

```cpp
#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>
#include "sparse_table.hpp"
```

## 共通仕様

```cpp
template <class S, auto op>
struct sparse_table;
```

S は要素の型、op は結合的かつ冪等な二項演算です。冪等とは、任意の x に対して op(x, x) が x になることです。op は S(S, S) として呼び出せることが必要です。

計算量は op と要素のコピーを定数時間とします。

## コンストラクタ / build

```cpp
sparse_table();
explicit sparse_table(const std::vector<S>& v);
void build(const std::vector<S>& v);
```

配列 v から前計算します。build は既存の内容を v から作り直します。引数なしの構築では空です。

**制約**：n = v.size() として n+1 は int の範囲内。

**計算量**：時間・空間ともに O(1 + n log(n + 2))。

## prod / size

```cpp
S prod(int l, int r) const;
int size() const;
```

prod は半開区間 [l, r) の要素を左から結合した結果を返します。size は配列の長さ n を返します。

**制約**：prod の引数は `0 <= l < r <= n`。

**計算量**：各 O(1)。
