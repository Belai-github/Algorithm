# divisors

正整数の正の約数を重複なく昇順で返します。

```cpp
#include <algorithm>
#include <vector>
using std::vector;
#include "divisors.hpp"
```

## API

```cpp
template <class T>
vector<T> divisors(T n);
```

`n` は 1 以上です。試し割りの終了判定で使う `i * i` を演算型で表現できる必要があります。`divisors(12)` は `{1, 2, 3, 4, 6, 12}` を返します。

約数の個数を `d` とすると、計算量は O(√n + d log(d + 1)) です。
