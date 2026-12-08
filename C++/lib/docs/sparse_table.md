# sparse_table

更新を伴わない配列について、区間の最小値などを求めます。二項演算 `op` は結合的かつ冪等である必要があります。冪等とは任意の値 `x` について `op(x, x) == x` が成り立つことです。

```cpp
#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>
#include "sparse_table.hpp"
```

## API

```cpp
template <class S, auto op>
struct sparse_table;

// sparse_table<S, op> のメンバ
sparse_table();
explicit sparse_table(const std::vector<S>& v);
void build(const std::vector<S>& v);
S prod(int l, int r) const;
int size() const;
```

コンストラクタと `build(v)` は配列から作り直します。引数なしでは空です。`n = v.size()` は `n + 1` が `int` に収まる範囲とします。`op` は `S(S, S)` として呼び出せる必要があります。構築の時間と領域は O(1 + n log(n + 2)) です。

`prod(l, r)` は半開区間 `[l, r)` の要素を左から結合した結果を返します。制約は `0 <= l < r <= n` です。`size()` は `n` を返します。どちらも O(1) です。各計算量は `op` と要素のコピーを定数時間としています。
