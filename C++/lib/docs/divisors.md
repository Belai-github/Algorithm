# divisors

正整数の正の約数を列挙します。

## インクルード

```cpp
#include <cassert>
#include <algorithm>
#include <vector>
using std::vector;
#include "divisors.hpp"
```

<a id="api"></a>

## divisors

```cpp
template <class T>
vector<T> divisors(T n);
```

$n$ の正の約数を重複なく昇順に並べた配列を返します。

**制約**

- $n\geq 1$。T は整数型。
- 試し割りの終了判定に使う `i * i` は演算型の範囲内。

**計算量**：約数の個数を $d$ として $O(\sqrt n+d\log(d+1))$。

## 使用例

```cpp
auto d = divisors(12);
assert((d == vector<int>{1, 2, 3, 4, 6, 12}));
```
