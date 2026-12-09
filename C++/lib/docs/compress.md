# compress

配列の値を、異なる値を昇順に並べたときの順位に置き換えます。

## インクルード

```cpp
#include <cassert>
#include <algorithm>
#include <vector>
using std::vector;
#include "compress.hpp"
```

<a id="api"></a>

## compress

```cpp
template <class T>
vector<int> compress(vector<T> vec);
```

各要素を 0-indexed の順位に変換した配列を返します。等しい値は同じ順位になります。戻り値の長さは入力と同じで、空配列も指定できます。

**制約**

- T の `<` は狭義弱順序を定め、`==` はその等価性と一致する。
- 配列の長さは int の範囲内。

**計算量**：長さを $n$ として時間 $O(n\log(n+2))$、補助領域 $O(n)$（要素の比較・コピーを定数時間とする）。

## 使用例

```cpp
vector<int> a{20, -4, 20, 8};
auto c = compress(a);
assert((c == vector<int>{2, 0, 2, 1}));
```
