# arbitrary_mod_convolution

AC Library の modint を係数とする多項式の畳み込みを、その modint の法で求めます。

## インクルード

```cpp
#include "arbitrary_mod_convolution.hpp"
```

## arbitrary_convolution

```cpp
template <class T>
std::vector<T> arbitrary_convolution(const std::vector<T>& a, const std::vector<T>& b);
```

$a$ と $b$ は低次から順に並べた係数列です。畳み込み $c$ を返します。

$$
c_k=\sum_{i+j=k} a_i b_j
$$

**戻り値**：どちらかが空なら空配列。それ以外では長さ `a.size() + b.size() - 1` の係数列。

**制約**

- `T` は ACL の静的または動的 modint です。動的 modint は係数を作る前に `T::set_mod` で法を設定してください。
- 両方の入力が空でない場合、結果の長さは 2 の 23 乗以下です。

**計算量**：結果の長さを $n$ として、時間 $O(n\log(n+1))$、領域 $O(n)$。

## 実装の概要

3種類のNTT用の素数で畳み込み、中国剰余定理で各係数を復元します。この 3 素数の積は、上の長さ制約と ACL の modint が扱える法の範囲で生じる整数係数の上限を超えています。

## 使用例

```cpp
#include <cassert>
#include "arbitrary_mod_convolution.hpp"

int main() {
    using mint = atcoder::modint;
    mint::set_mod(1000000007);
    const std::vector<mint> a{1, 2, 3}, b{4, 5};
    const auto c = arbitrary_convolution(a, b);
    assert((c == std::vector<mint>{4, 13, 22, 15}));
}
```
