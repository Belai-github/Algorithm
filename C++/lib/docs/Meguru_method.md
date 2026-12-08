# Meguru_method

偽から真に変わる単調な判定関数について、境界を二分探索します。

```cpp
#include <functional>
#include <type_traits>
using std::function;
using std::is_convertible_v;
#include "Meguru_method.hpp"
```

## API

```cpp
template <class Judge>
int Meguru_method(int ng, int ok, Judge& judge);
template <class Judge>
double Meguru_method(double ng, double ok, Judge& judge, double delta = 1e-9);
```

`ng <= ok` とし、`judge(ok)` が真である必要があります。区間内では、真になった点より右はすべて真とします。`judge` は対応する引数型で呼び出せる関数オブジェクトを左辺値で渡します。

整数版は `judge(i)` が真となる区間内の最小の整数を返します。`ok - ng` は `int` の範囲に収めます。計算量は O(log(ok - ng + 2)) です。

実数版は `judge(ng)` が真なら `ng` を返します。それ以外では、偽の左端と真の右端の幅が `delta` 以下になるまで絞り、真の右端を返します。有限な端点と正の有限な `delta` を使い、差が有限で、幅が `delta` より大きい間は丸め後の中点が両端と異なる必要があります。丸めを除いた反復回数は O(log(2 + (ok - ng) / delta)) です。

各計算量は判定関数を定数時間としています。
