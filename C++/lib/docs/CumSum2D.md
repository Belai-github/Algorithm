# CumSum2D

二次元配列を前処理し、長方形内の要素の和を求めます。

## インクルード

```cpp
#include <vector>
using std::vector;
#include "CumSum2D.hpp"
```

## コンストラクタ

```cpp
CumSum2D(const vector<vector<T>>& v);
```

H 行 W 列の配列から二次元累積和を構築します。公開メンバ s[x][y] は先頭 x 行、先頭 y 列の和です。

**制約**

- H は1以上。各行の長さは W。
- H+1、W+1 は int の範囲内。
- T{} は加法の単位元。
- 加減算の途中結果は T で表現可能。

**計算量**：時間・空間ともに O((H + 1)(W + 1))。

## query

```cpp
T query(int x1, int y1, int x2, int y2);
```

行 [x1, x2)、列 [y1, y2) の長方形に含まれる要素の和を返します。添字は0-indexedで、空の長方形も指定できます。

**制約**：`0 <= x1 <= x2 <= H`、`0 <= y1 <= y2 <= W`。

**計算量**：O(1)。

## 使用例

```cpp
vector<vector<int>> a{{1, 2, 3}, {4, 5, 6}};
CumSum2D<int> s(a);
assert(s.query(0, 1, 2, 3) == 16);
```

