# CumSum2D

二次元配列を前処理し、長方形内の要素の和を求めます。

```cpp
#include <vector>
using std::vector;
#include "CumSum2D.hpp"
```

## API

```cpp
// CumSum2D<T> のメンバ
CumSum2D(const vector<vector<T>>& v);
T query(int x1, int y1, int x2, int y2);
```

行数 `H` は 1 以上とし、全行の列数 `W` を揃えます。`T{}` が和の零元を表し、加減算の途中結果が `T` の表現範囲に収まる必要があります。行・列の長さに 1 を加えた値は `int` に収めてください。

`query(x1, y1, x2, y2)` は行 `[x1, x2)`、列 `[y1, y2)` の和を返します。添字は 0 始まりで、各範囲は空でも構いません。制約は `0 <= x1 <= x2 <= H`、`0 <= y1 <= y2 <= W` です。

構築の時間と領域は O((H + 1)(W + 1))、クエリは O(1) です。公開メンバ `s[x][y]` には先頭 `x` 行、先頭 `y` 列の和が入ります。
