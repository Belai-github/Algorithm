# mod_pow

繰り返し二乗法で整数の累乗の剰余を求めます。

## インクルード

```cpp
#include <cassert>
constexpr int MOD = 998244353;
#include "mod_pow.hpp"
```

<a id="api"></a>

## mod_pow

```cpp
long long mod_pow(long long a, long long n, const long long& mod = (long long)MOD);
```

$a^n$ の mod による剰余を求めます。

| 条件 | 戻り値 |
| --- | --- |
| $n>0$ | $a^n$ と合同な、0 以上 mod 未満の整数 |
| $n=0$ | 1（mod が 1 の場合も 1） |

**制約**

- $n\geq0$、mod は正。a は負でもよい。
- ヘッダの読み込み前に MOD を定義する。
- コンパイラの `__int128_t` 拡張を使用できること。

**計算量**：$O(\log(n+2))$。

## 使用例

```cpp
assert(mod_pow(2, 10, 1000) == 24);
assert(mod_pow(-2, 3, 5) == 2);
```
