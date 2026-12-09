# Euclid

非負整数の最大公約数と最小公倍数を求めます。

## インクルード

```cpp
#include <cassert>
#include "Euclid.hpp"
```

<a id="api"></a>

## gcd

```cpp
template <class T> T gcd(T a, T b);
```

$a$、$b$ の最大公約数を返します。$a=b=0$ なら 0 です。

**制約**：$a,b\geq 0$。T は整数型。

**計算量**：両方が正なら $O(\log(\min(a,b)+1))$、一方が 0 なら $O(1)$。

## lcm

```cpp
template <class T> T lcm(T a, T b);
```

$a$、$b$ の最小公倍数を返します。一方が 0 なら 0 です。

**制約**

- $a,b\geq 0$ かつ、少なくとも一方が正。
- 最小公倍数が T の範囲内。

**計算量**：gcd と同じ。

## 使用例

```cpp
assert(::gcd(12, 18) == 6);
assert(::lcm(12, 18) == 36);
```

標準ライブラリの同名関数と併用する場合は、グローバル名前空間の関数を `::gcd`、`::lcm` と指定できます。
