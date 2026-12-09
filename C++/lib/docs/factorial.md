# factorial

階乗・逆階乗を前計算し、二項係数を求めます。

## インクルード

```cpp
#include <cassert>
#include <vector>
#include <atcoder/modint>
using std::vector;
using mint = atcoder::modint998244353;
#include "factorial.hpp"
```

ヘッダを読み込む前に係数型 `mint` を定義します。動的 modint を使用する場合は、法を設定してから前計算します。法を変更したら再度前計算します。

<a id="api"></a>

## fact_init

```cpp
void fact_init(int m = 1000000);
```

長さ $m+1$ のグローバル配列 `fact`、`invf` に階乗と逆階乗を格納します。

$$
\mathrm{fact}_i=i!,\qquad \mathrm{invf}_i=(i!)^{-1}
$$

**制約**

- $m\geq0$ かつ $m+1$ は int の範囲内。
- $m!$ が法の下で可逆。

**計算量**：$O(m+1)$ 回の乗算と1回の逆元計算。領域 $O(m+1)$。

## comb

```cpp
mint comb(long long n, long long r);
```

二項係数を返します。

$$
\binom nr=\frac{n!}{r!(n-r)!}
$$

$r<0$ または $n<r$ の場合は 0 です。

**制約**：それ以外の場合は前計算済みで、$0\leq r\leq n\leq m$。

**計算量**：$O(1)$。

## 使用例

```cpp
fact_init(100);
assert(comb(5, 2).val() == 10);
assert(comb(5, 6).val() == 0);
```
