# compress

配列の値を、異なる値だけを昇順に並べたときの 0 始まりの順位に置き換えます。

```cpp
#include <algorithm>
#include <vector>
using std::vector;
#include "compress.hpp"
```

## API

```cpp
template <class T>
vector<int> compress(vector<T> vec);
```

たとえば `{20, -4, 20, 8}` は `{2, 0, 2, 1}` になります。返す配列の長さは元と同じです。空の入力には空の配列を返します。

要素の `<` は狭義弱順序を定め、`==` はその順序の等価性と一致する必要があります。配列の長さは `int` に収めます。長さを `n` とすると計算量は O(n log(n + 2))、補助領域は O(n) です。
