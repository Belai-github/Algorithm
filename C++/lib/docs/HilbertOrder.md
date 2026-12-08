# HilbertOrder

正方形内の格子点をヒルベルト曲線の巡回順に並べるための整数を返します。

```cpp
#include <cassert>
#include <utility>
using std::pair;
using std::swap;
#include "HilbertOrder.hpp"
```

## API

```cpp
long long HilbertOrder(long long x, long long y, int log = 25);
long long HilbertOrder(const pair<long long, long long>& p, int log = 20);
```

一辺の長さは 2 の `log` 乗です。`log` は 0 以上 31 以下とし、`x`、`y` は 0 以上かつ一辺の長さ未満とします。`p` を渡した場合は `p.first`、`p.second` を座標とします。戻り値は 0 始まりの巡回順です。異なる点には異なる値を返します。

計算量は O(log + 1) です。
