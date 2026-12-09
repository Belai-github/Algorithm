# prime_factors

試し割りで正整数を素因数分解します。

## インクルード

```cpp
#include <cassert>
#include <unordered_map>
using std::unordered_map;
#include "prime_factors.hpp"
```

<a id="api"></a>

## prime_factors

```cpp
template <class T>
unordered_map<T, int> prime_factors(T n);
```

素因数をキー、指数を値とする連想配列を返します。$n=1$ では空です。

**制約**

- $n\geq1$。T は整数型。
- 終了判定に使う `i * i` は演算型の範囲内。

**計算量**：期待 $O(\sqrt n)$。

## 使用例

```cpp
auto f = prime_factors(12); // 12 = 2^2 * 3
assert(f[2] == 2 && f[3] == 1);
```

同じ上限以下の整数を繰り返し分解する場合は [SmallestPrimeFactor](SmallestPrimeFactor.md) を参照してください。両ヘッダを読み込む場合、試し割り版は `prime_factors<T>(n)` と型を明示できます。
