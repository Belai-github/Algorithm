# prime_factors

試し割りで正整数を素因数分解します。

```cpp
#include <unordered_map>
using std::unordered_map;
#include "prime_factors.hpp"
```

## API

```cpp
template <class T>
unordered_map<T, int> prime_factors(T n);
```

素因数をキー、指数を値とした連想配列を返します。たとえば `prime_factors(12)` は 2 に対して 2、3 に対して 1 を格納します。`n == 1` の結果は空です。`n` は 1 以上とし、終了判定の `i * i` が演算型の範囲内である必要があります。

計算量は試し割りを含めて期待 O(√n) です。同じ上限以下の整数を繰り返し分解する場合は [SmallestPrimeFactor の仕様書](SmallestPrimeFactor.md) を参照してください。
