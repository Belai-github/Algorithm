# FPS

形式的冪級数を係数列として扱います。添字 `i` は次数 `i` の係数を表します。係数列の外側は 0 とみなし、末尾の 0 も係数列の長さに数えます。

```cpp
#include <bits/stdc++.h>
#include <atcoder/convolution>
using namespace std;
using atcoder::convolution;
using mint = atcoder::modint998244353;
#include "FPS.hpp"
```

ヘッダを読み込む前に `mint` を定義します。係数型には、AC Library の畳み込みに対応する静的 modint を使います。法を素数 `p` とする場合、畳み込みに渡す空でない係数列の長さを `a`、`b` とすると、`a + b - 1` 以上の最小の 2 冪が `p - 1` を割り切る必要があります。この条件は各操作の内部で行う畳み込みにも適用されます。[AC Library の Convolution](https://atcoder.github.io/ac-library/production/document_ja/convolution.html)

## コンストラクタ

```cpp
FPS();
explicit FPS(int n);
FPS(mint c);
FPS(const vector<mint>& v);
template <class T> FPS(const vector<T>& v);
template <class It> FPS(It first, It last);
FPS(const initializer_list<mint>& il);
```

引数なしでは空の係数列、`n` では長さ `n` の 0 列、`c` では長さ 1 の定数列を作ります。配列、イテレータ範囲、初期化子リストを渡すと、低次から順に係数を格納します。たとえば `FPS(3)` は係数が 3 個の 0 列、`FPS{3}` は定数 3 です。

`FPS` は `vector<mint>` を公開継承しているため、`size()`、`resize()`、`f[i]` などを使えます。主な演算では長さを `int` で扱います。係数数と内部計算の長さは、`int` と畳み込みの制約を満たす範囲に収めてください。

計算量は生成する係数数に比例します。イテレータ範囲の構築には範囲の走査も含みます。

## 四則演算

`f`、`g` を FPS、`c` を `mint` とします。計算量の `n`、`m` はそれぞれ `f.size()`、`g.size()` です。

| 式 | 結果 | 計算量 |
| --- | --- | --- |
| `f + g`、`f - g` | 和、差。長さは両者の長さの最大値 | O(n + m) |
| `f + c`、`c + f`、`f - c`、`c - f` | スカラーを定数として加減算。空列は長さ 1 に拡張 | O(n + 1) |
| `f * g` | 畳み込み。どちらかが空なら空列、それ以外は長さ `n + m - 1` | O((n + m) log(n + m + 2)) |
| `f * c`、`c * f`、`f / c` | 各係数を `c` 倍、または `c` で除算。長さは `n` | O(n + 1) |
| `f / g` | 級数としての商。詳細は下記 | O(m + n log(n + 2)) |
| `c / f` | `c * f.inv(n)` | O(n log(n + 2)) |

`+=`、`-=`、`*=`、`/=` は左辺を更新し、その参照を返します。スカラーの `+=` と `-=` は O(1) です。スカラーで割るには `c` の逆元が必要です。

`f / g` では、`g` の最初の非零係数の添字を `v` とし、両方から次数 `v` の単項式をくくり出して商を求めます。制約は `g` が非零で、`f` の次数 `v` 未満の係数がすべて 0 であることです。返る長さは `max(0, n - v)` です。多項式として商と余りが必要なら `poly_div` を使います。

## inv / log / exp / pow

```cpp
FPS inv(int deg = -1) const;
FPS log(int deg = -1) const;
FPS exp(int deg = -1) const;
FPS pow(long long k, int deg = -1) const;
```

`deg` は残す低次の係数数です。引数は `-1` または 0 以上とします。計算量の `d` は `deg` が `-1` なら入力長 `n`、それ以外なら `deg` です。

| API | 戻り値 | 制約 | 計算量 |
| --- | --- | --- | --- |
| `inv(deg)` | 逆元の先頭 `d` 係数 | 非空で、定数項が可逆 | O(1 + d log(d + 2)) |
| `log(deg)` | 形式対数。結果の長さは下記 | 非空で、定数項が 1 | O((n + d) log(n + d + 2)) |
| `exp(deg)` | 形式指数の先頭 `d` 係数 | 非空で、定数項が 0 | O(1 + d log(d + 2)) |
| `pow(k, deg)` | `k` 乗の先頭 `d` 係数。`k == 0` なら定数 1 を長さ `d` に調整 | 非空で、`k >= 0` | O(n + d log(d + 2) + log(k + 2)) |

`log` は `f.diff() * f.inv(deg)` を積分します。`deg` を指定すると、積分結果を最大 `deg` 係数に切り詰めます。短い結果は 0 埋めしません。たとえば定数 1 の対数は `log(5)` でも長さ 1 の 0 列です。`log()` では積分結果をそのまま返すため、入力長 `n >= 1` に対して結果は長さ `2*n - 1` です。

`log`、`exp`、`pow` の内部の積分で割る整数は、すべて法の下で可逆である必要があります。`log` は切り詰めの前に積分するため、その時点で使う分母にこの制約がかかります。計算量では係数の演算を定数時間としています。

## diff / integral

```cpp
FPS diff() const;
FPS integral() const;
```

`diff()` は微分を返します。長さは `max(0, n - 1)` です。`integral()` は積分定数を 0 とした積分を返します。長さは `n + 1` です。積分では 1 から `n` までの整数がすべて可逆である必要があります。いずれも計算量は O(n + 1) です。

## poly_div / poly_quotient / poly_modulo

```cpp
pair<FPS, FPS> poly_div(FPS g) const;
FPS poly_quotient(const FPS& g) const;
FPS poly_modulo(const FPS& g) const;
```

`poly_div(g)` は多項式除算の商と余りをこの順で返します。`poly_quotient(g)` は商、`poly_modulo(g)` は余りを返します。除数 `g` は非空とし、最高次係数を末尾に置いてください。その係数は可逆である必要があります。

`n < m` のときは空の商と元の係数列を返します。`n >= m` のとき、商の長さは `n - m + 1`、余りの長さは `m - 1` です。

計算量は `n < m` なら O(n + m)、それ以外は O(n log(n + 2)) です。

## multipoint_evaluation

```cpp
vector<mint> multipoint_evaluation(const vector<mint>& xs) const;
```

各点 `xs[i]` での多項式の値を入力順に返します。評価点の重複を許します。空の係数列はどの点でも 0 です。

評価点数を `m` とすると、計算量は O(n log(n + 2) + m log²(m + 2)) です。

## weighted_power_sum

```cpp
FPS weighted_power_sum(const vector<mint>& as, const vector<mint>& cs, int n = -1);
```

係数 `k` が各点 `as[i]` の `k` 乗に重み `cs[i]` を掛けた総和となる級数を、先頭 `n` 係数まで返します。0 乗は 1 とします。

`as.size() == cs.size()` が必要です。点数 `m` が 0 なら空列を返します。それ以外で `n == -1` のときは `m + 1` 係数を返します。`n` を指定する場合は 0 以上とします。

計算量は O(n log(n + 2) + m log²(m + 2)) です。計算量の `n` は実際に求める係数数です。

## 使用例

```cpp
#include <bits/stdc++.h>
#include <atcoder/convolution>
using namespace std;
using atcoder::convolution;
using mint = atcoder::modint998244353;
#include "FPS.hpp"

int main() {
    FPS f{1, -1};
    FPS g = f.inv(4);                      // {1, 1, 1, 1}
    FPS p{1, 2, 1};
    auto [q, r] = p.poly_div(FPS{1, 1});   // q = {1, 1}, r = {0}
    auto ys = p.multipoint_evaluation({0, 2, 2});
    assert((ys == vector<mint>{1, 9, 9}));
    assert((g == FPS{1, 1, 1, 1}));
    assert((q == FPS{1, 1} && r == FPS{0}));
}
```
