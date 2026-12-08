# Meguru_method

偽から真に変わる単調な判定関数について、境界を二分探索します。

## インクルード

```cpp
#include <functional>
#include <type_traits>
using std::function;
using std::is_convertible_v;
#include "Meguru_method.hpp"
```

## 共通の制約

- ng は ok 以下で、judge(ok) は真。
- 区間内で、judge が真となる点より右では常に真。
- judge は対応する引数型で呼び出せる関数オブジェクトを左辺値で渡す。

計算量は judge の呼び出しを定数時間とします。

## 整数版

```cpp
template <class Judge>
int Meguru_method(int ng, int ok, Judge& judge);
```

judge(i) が真となる区間内の最小の整数を返します。

**制約**：ok − ng は int の範囲内。

**計算量**：O(log(ok − ng + 2))。

## 実数版

```cpp
template <class Judge>
double Meguru_method(double ng, double ok, Judge& judge, double delta = 1e-9);
```

judge(ng) が真なら ng を返します。それ以外では、偽の左端と真の右端の幅が delta 以下になるまで絞り、真の右端を返します。

**制約**

- ng、ok、その差が有限。
- delta は正の有限値。
- 幅が delta より大きい間、丸め後の中点は両端と異なること。

**計算量**：丸めを除いた反復回数は O(log(2 + (ok − ng) / delta))。
