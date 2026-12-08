# factorial

階乗と逆階乗を前計算し、二項係数を求めます。

```cpp
#include <cassert>
#include <vector>
#include <atcoder/modint>
using std::vector;
using mint = atcoder::modint998244353;
#include "factorial.hpp"
```

## API

```cpp
void fact_init(int m = 1000000);
mint comb(long long n, long long r);
```

ヘッダを読み込む前に係数型 `mint` を定義します。`fact_init(m)` はグローバル配列 `fact` と `invf` に 0 から `m` までの階乗と逆階乗を格納します。`m` は 0 以上とし、`m + 1` は `int` に収まり、`m!` は法の下で可逆である必要があります。動的 modint では法を設定してから前計算します。法を変えた場合は改めて前計算が必要です。

`comb(n, r)` は `n` 個から `r` 個を選ぶ組合せの数を返します。`r < 0` または `n < r` なら 0 です。それ以外では `0 <= r <= n <= m` を満たす範囲で、前計算後に使用します。

前計算には O(m + 1) の乗算、1 回の逆元計算、O(m + 1) の領域が必要です。`comb` は O(1) です。
