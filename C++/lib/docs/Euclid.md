# Euclid

ユークリッドの互除法で最大公約数と最小公倍数を求めます。

```cpp
#include "Euclid.hpp"
```

## API

```cpp
template <class T> T gcd(T a, T b);
template <class T> T lcm(T a, T b);
```

`gcd(a, b)` は非負整数 `a`、`b` の最大公約数を返します。`gcd(0, 0)` は 0 です。`lcm(a, b)` は最小公倍数を返します。`lcm` は少なくとも一方が正であり、結果が `T` に収まる場合に使用します。

両方が正のときの計算量は O(log(min(a, b) + 1))、一方が 0 なら O(1) です。
