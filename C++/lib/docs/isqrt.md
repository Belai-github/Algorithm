# isqrt

非負整数の平方根を切り下げた整数を求めます。

## インクルード

```cpp
#include <cassert>
#include "isqrt.hpp"
```

<a id="api"></a>

## isqrt

```cpp
unsigned long isqrt(unsigned long long n);
```

$\lfloor\sqrt n\rfloor$ を整数演算で求めます。

**制約**：64ビットの unsigned long long と、GCC または Clang の `__builtin_clzll` を使用できる環境。

**計算量**：$O(1+\log\log(n+2))$。

## 使用例

```cpp
assert(isqrt(0) == 0);
assert(isqrt(15) == 3);
assert(isqrt(16) == 4);
```

[実装の参考資料](https://trap.jp/post/2728/)
