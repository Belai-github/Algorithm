# mod_pow

繰り返し二乗法で整数の累乗の剰余を求めます。

```cpp
constexpr int MOD = 998244353;
#include "mod_pow.hpp"
```

## API

```cpp
long long mod_pow(long long a, long long n, const long long& mod = (long long)MOD);
```

指数 `n` は 0 以上、法 `mod` は正とします。底 `a` は負でも構いません。`n > 0` なら 0 以上 `mod` 未満の剰余を返します。`n == 0` では常に 1 を返し、`mod == 1` の場合もこの戻り値になります。

ヘッダを読み込む前に `MOD` を定義します。実装にはコンパイラの `__int128_t` 拡張が必要です。計算量は O(log(n + 2)) です。
