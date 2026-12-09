# SmallestPrimeFactor

最小素因数を前計算し、同じ上限内の整数を繰り返し素因数分解します。

## インクルード

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "SmallestPrimeFactor.hpp"
```

<a id="api"></a>

## spf_init

```cpp
void spf_init(long long n = 10000000);
```

グローバル配列 `spf` を長さ $n+1$ に作り直します。

| 添字 i | spf[i] |
| --- | --- |
| 0, 1 | -1 |
| 2 以上 | i の最小素因数 |

**制約**

- $n\geq 1$。
- 篩の終了判定に使う `i * i` と倍数の加算 `j += i` は int の範囲内。

**計算量**：時間 $O(n\log\log(n+2))$、領域 $O(n)$。

## prime_factors

```cpp
unordered_map<long long, int> prime_factors(long long n);
```

素因数をキー、指数を値とする連想配列を返します。$n=1$ では空です。

**制約**：前計算済みで、$1\leq n\leq m$。ここで $m$ は前計算した上限です。

**計算量**：重複を含む素因数の個数を $k$ として期待 $O(k+1)$。

## 使用例

```cpp
spf_init(100);
auto f = prime_factors(60LL);
assert(f[2] == 2 && f[3] == 1 && f[5] == 1);
```

前計算なしの分解には [prime_factors.hpp](prime_factors.md) を使用できます。両ヘッダを読み込んだ場合、long long の通常の呼び出しではこちらの非テンプレート関数が選ばれます。試し割り版は `prime_factors<long long>(n)` と指定できます。
