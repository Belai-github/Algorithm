# isqrt

非負整数の平方根を整数に切り下げて返します。浮動小数点演算は使いません。

```cpp
#include "isqrt.hpp"
```

## API

```cpp
unsigned long isqrt(unsigned long long n);
```

`isqrt(0)` は 0、`isqrt(15)` は 3、`isqrt(16)` は 4 です。実装は 64 ビットの `unsigned long long` と GCC または Clang の `__builtin_clzll` を前提とします。

計算量は O(1 + log log(n + 2)) です。[実装の参考資料](https://trap.jp/post/2728/)
