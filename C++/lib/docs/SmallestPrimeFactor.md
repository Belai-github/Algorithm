# SmallestPrimeFactor

各整数の最小素因数を前計算し、同じ上限内での素因数分解に使います。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "SmallestPrimeFactor.hpp"
```

## API

```cpp
void spf_init(long long n = 10000000);
unordered_map<long long, int> prime_factors(long long n);
```

`spf_init(n)` はグローバル配列 `spf` を長さ `n + 1` に作り直します。`spf[i]` は `i >= 2` に対して最小素因数で、`spf[0]` と `spf[1]` は `-1` です。上限は 1 以上とし、内部のふるいで使う積と倍数の加算が `int` に収まる必要があります。計算量は O(n log log n)、領域は O(n) です。

`prime_factors(n)` は素因数をキー、指数を値とした連想配列を返します。前計算が済んでおり、`1 <= n < spf.size()` が必要です。`n == 1` なら空です。重複込みの素因数の個数を `k` として期待 O(k + 1) です。前計算を行わずに分解する関数は [prime_factors.hpp の仕様書](prime_factors.md) を参照してください。
