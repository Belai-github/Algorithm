# Sieve_of_Eratosthenes

0 から指定した上限までの素数判定表を作ります。

```cpp
#include <vector>
using std::vector;
#include "Sieve_of_Eratosthenes.hpp"
```

## API

```cpp
vector<bool> Sieve_of_Eratosthenes(int n = 1000000);
```

長さ `n + 1` の配列を返します。`result[i]` は `i` が素数のときだけ `true` です。`n` は 1 以上とし、内部の `i * i` や倍数を進める加算が `int` の範囲に収まるようにします。

計算量は O(n log log n) です。使用領域は O(n) ビットです。
