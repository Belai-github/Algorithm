# Sieve_of_Eratosthenes

エラトステネスの篩で、指定した上限までの素数判定表を作ります。

## インクルード

```cpp
#include <cassert>
#include <vector>
using std::vector;
#include "Sieve_of_Eratosthenes.hpp"
```

<a id="api"></a>

## Sieve_of_Eratosthenes

```cpp
vector<bool> Sieve_of_Eratosthenes(int n = 1000000);
```

長さ $n+1$ の配列を返します。`result[i]` は $i$ が素数なら `true`、それ以外なら `false` です。

**制約**

- $n\geq 1$。
- $n+1$、篩の終了判定に使う `i * i`、倍数を進める `j += i` は int の範囲内。

**計算量**：時間 $O(n\log\log(n+2))$、領域 $O(n)$ ビット。

## 使用例

```cpp
auto p = Sieve_of_Eratosthenes(10);
assert(p[2] && p[7]);
assert(!p[1] && !p[9]);
```
