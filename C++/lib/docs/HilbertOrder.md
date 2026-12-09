# HilbertOrder

正方形内の格子点をヒルベルト曲線の順序に対応する整数へ変換します。

## インクルード

```cpp
#include <cassert>
#include <utility>
using std::pair;
using std::swap;
#include "HilbertOrder.hpp"
```

<a id="api"></a>

## HilbertOrder

```cpp
long long HilbertOrder(long long x, long long y, int log = 25);
long long HilbertOrder(const pair<long long, long long>& p, int log = 20);
```

一辺の長さ $2^k$ の正方形で、点 $(x,y)$ の巡回順を返します。ここで $k$ は引数 `log` の値です。

| 引数の形式 | 座標 | log の既定値 |
| --- | --- | --- |
| x, y | (x, y) | 25 |
| p | (p.first, p.second) | 20 |

**戻り値**：$0$ 以上 $2^{2k}$ 未満の整数。異なる格子点には異なる値が対応します。

**制約**

- $0\leq k\leq 31$。
- $0\leq x,y<2^k$。

**計算量**：$O(k+1)$。

## 使用例

```cpp
// 一辺 2 の正方形
assert(HilbertOrder(0, 0, 1) == 0);
assert(HilbertOrder(0, 1, 1) == 1);
assert(HilbertOrder(1, 1, 1) == 2);
assert(HilbertOrder(1, 0, 1) == 3);
```
