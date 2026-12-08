# FPS

形式的冪級数と多項式を係数列として扱います。添字 `i` は次数 `i` の係数です。

## インクルード

```cpp
#include <bits/stdc++.h>
#include <atcoder/convolution>
using namespace std;
using atcoder::convolution;
using mint = atcoder::modint998244353;
#include "FPS.hpp"
```

## 基本的な使い方

```cpp
FPS f{1, -1};             // 1 - x
FPS g = f.inv(4);         // {1, 1, 1, 1}
FPS p{1, 2, 1};           // 1 + 2x + x^2
auto [q, r] = p.poly_div(FPS{1, 1}); // q = {1, 1}, r = {0}
```

## 共通仕様

- 係数は低次から順に格納します。係数列の範囲外は 0 とみなします。
- 長さには末尾の 0 も含みます。以下、`n = f.size()`、`m = g.size()` とします。
- `FPS` は `vector<mint>` を公開継承しており、`f[i]`、`size()`、`resize()` などを使えます。
- 係数数と内部計算の長さは `int` の範囲内です。
- 計算量は係数の演算を定数時間としたものです。

**係数型の制約**

ヘッダを読み込む前に `mint` を定義します。AC Libraryの畳み込みに対応する静的 modint を使います。法を素数 p、畳み込みに渡す空でない係数列の長さを a、b とすると、a+b−1 以上の最小の2冪が p−1 を割り切ることが必要です。各演算の内部で行う畳み込みにもこの制約が適用されます。

[AC Library の Convolution](https://atcoder.github.io/ac-library/production/document_ja/convolution.html)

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

| 構築式 | 結果 |
| --- | --- |
| `FPS()` | 空の係数列 |
| `FPS(n)` | 長さ n の零列 |
| `FPS(c)`（c は mint） | 定数 c（長さ1） |
| `FPS(v)` | v の各要素を係数にする |
| `FPS(first, last)` | イテレータ範囲の各要素を係数にする |
| `FPS{a, b, ...}` | 定数項から順に a、b、… を格納 |

例えば `FPS(3)` は `{0, 0, 0}`、`FPS{3}` は `{3}` です。

**制約**：長さ n は非負。配列・範囲の要素は `mint` に変換可能であること。

**計算量**：生成する係数数に比例します。イテレータ範囲の構築では範囲の走査時間も含みます。

## 四則演算

`f`、`g` は FPS、`c` は mint です。

| 式 | 結果 | 長さ | 計算量 |
| --- | --- | --- | --- |
| `f + g`、`f - g` | 和、差 | max(n, m) | O(n + m) |
| `f + c`、`c + f`、`f - c`、`c - f` | c を定数とした和、差 | max(n, 1) | O(n + 1) |
| `f * g` | 畳み込み | どちらかが空なら 0、それ以外は n+m−1 | O((n + m) log(n + m + 2)) |
| `f * c`、`c * f` | 各係数を c 倍 | n | O(n + 1) |
| `f / c` | 各係数を c で除算 | n | O(n + 1) |
| `c / f` | `c * f.inv(n)` | n | O(n log(n + 2)) |
| `f / g` | 形式的冪級数としての商 | 下記 | O(m + n log(n + 2)) |

スカラーでの除算には c の逆元が必要です。`c / f` の制約は [inv](#inv) と同じです。

複合代入演算子 `+=`、`-=`、`*=`、`/=` は左辺を更新し、その参照を返します。スカラーの `+=` と `-=` は O(1) です。

### 級数としての除算

```cpp
FPS q = f / g;
```

g の最初の非零係数の添字を v とします。f と g の両方から次数 v の単項式をくくり出し、その商を先頭 max(0, n−v) 係数まで求めます。

**制約**

- g は非零。
- f の次数 v 未満の係数はすべて 0。
- g の最初の非零係数は可逆。

多項式の商と余りを求める場合は [poly_div](#poly_div--poly_quotient--poly_modulo) を使います。

## 逆元・対数・指数・累乗

各演算の `deg` は求める低次の係数数です。既定値は -1 です。以下の計算量では d を、`deg == -1` なら n、それ以外なら deg とします。

**共通の制約**：f は非空。deg は -1 または非負整数。積分で割る整数は法の下で可逆であること（log、exp、pow）。

### inv

```cpp
FPS inv(int deg = -1) const;
```

形式的冪級数の逆元を先頭 d 係数まで返します。

**制約**：定数項が可逆。

**計算量**：O(1 + d log(d + 2))。

### log

```cpp
FPS log(int deg = -1) const;
```

形式的冪級数の対数を返します。微分と逆元の積を積分して求めます。

**戻り値の長さ**

| 条件 | 長さ |
| --- | --- |
| deg を省略、または -1 | 2n−1 |
| deg を指定し、n が2以上 | deg |
| deg を指定し、n が1 | min(1, deg) |

例えば `FPS{1}.log(5)` は `{0}` です。

**制約**：定数項が 1。切り詰め前の積分で使うすべての分母が可逆であること。

**計算量**：O((n + d) log(n + d + 2))。

### exp

```cpp
FPS exp(int deg = -1) const;
```

形式的冪級数の指数を先頭 d 係数まで返します。

**制約**：定数項が 0。

**計算量**：O(1 + d log(d + 2))。

### pow

```cpp
FPS pow(long long k, int deg = -1) const;
```

f の k 乗を先頭 d 係数まで返します。k が0なら定数1を長さ d に調整した係数列です。

**制約**：k は非負。累乗の計算で逆元を求める場合、最初の非零係数は可逆であること。

**計算量**：O(n + d log(d + 2) + log(k + 2))。

## diff

```cpp
FPS diff() const;
```

微分を返します。長さは max(0, n−1) です。

**計算量**：O(n + 1)。

## integral

```cpp
FPS integral() const;
```

積分定数を 0 とした積分を返します。長さは n+1 です。

**制約**：1 から n までの整数がすべて法の下で可逆。

**計算量**：O(n + 1)。

## poly_div / poly_quotient / poly_modulo

```cpp
pair<FPS, FPS> poly_div(FPS g) const;
FPS poly_quotient(const FPS& g) const;
FPS poly_modulo(const FPS& g) const;
```

多項式として f を g で割ります。

| API | 戻り値 |
| --- | --- |
| `poly_div(g)` | 商、余りの組 |
| `poly_quotient(g)` | 商 |
| `poly_modulo(g)` | 余り |

| 条件 | 商の長さ | 余りの長さ |
| --- | --- | --- |
| n が m 未満 | 0 | n（元の f） |
| n が m 以上 | n−m+1 | m−1 |

**制約**：g は非空で、末尾に可逆な最高次係数を持つこと。

**計算量**：n が m 未満なら O(n + m)、それ以外は O(n log(n + 2))。

## multipoint_evaluation

```cpp
vector<mint> multipoint_evaluation(const vector<mint>& xs) const;
```

各点での多項式の値 f(xs[i]) を入力順に返します。評価点の重複を許します。空の係数列はすべての点で 0 です。

**計算量**：評価点数を m として O(n log(n + 2) + m log²(m + 2))。

## weighted_power_sum

```cpp
FPS weighted_power_sum(const vector<mint>& as, const vector<mint>& cs, int n = -1);
```

点数を $m$ とし、$a_i=# FPS

形式的冪級数と多項式を係数列として扱います。添字 `i` は次数 `i` の係数です。

## インクルード

```cpp
#include <bits/stdc++.h>
#include <atcoder/convolution>
using namespace std;
using atcoder::convolution;
using mint = atcoder::modint998244353;
#include "FPS.hpp"
```

## 基本的な使い方

```cpp
FPS f{1, -1};             // 1 - x
FPS g = f.inv(4);         // {1, 1, 1, 1}
FPS p{1, 2, 1};           // 1 + 2x + x^2
auto [q, r] = p.poly_div(FPS{1, 1}); // q = {1, 1}, r = {0}
```

## 共通仕様

- 係数は低次から順に格納します。係数列の範囲外は 0 とみなします。
- 長さには末尾の 0 も含みます。以下、`n = f.size()`、`m = g.size()` とします。
- `FPS` は `vector<mint>` を公開継承しており、`f[i]`、`size()`、`resize()` などを使えます。
- 係数数と内部計算の長さは `int` の範囲内です。
- 計算量は係数の演算を定数時間としたものです。

**係数型の制約**

ヘッダを読み込む前に `mint` を定義します。AC Libraryの畳み込みに対応する静的 modint を使います。法を素数 p、畳み込みに渡す空でない係数列の長さを a、b とすると、a+b−1 以上の最小の2冪が p−1 を割り切ることが必要です。各演算の内部で行う畳み込みにもこの制約が適用されます。

[AC Library の Convolution](https://atcoder.github.io/ac-library/production/document_ja/convolution.html)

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

| 構築式 | 結果 |
| --- | --- |
| `FPS()` | 空の係数列 |
| `FPS(n)` | 長さ n の零列 |
| `FPS(c)`（c は mint） | 定数 c（長さ1） |
| `FPS(v)` | v の各要素を係数にする |
| `FPS(first, last)` | イテレータ範囲の各要素を係数にする |
| `FPS{a, b, ...}` | 定数項から順に a、b、… を格納 |

例えば `FPS(3)` は `{0, 0, 0}`、`FPS{3}` は `{3}` です。

**制約**：長さ n は非負。配列・範囲の要素は `mint` に変換可能であること。

**計算量**：生成する係数数に比例します。イテレータ範囲の構築では範囲の走査時間も含みます。

## 四則演算

`f`、`g` は FPS、`c` は mint です。

| 式 | 結果 | 長さ | 計算量 |
| --- | --- | --- | --- |
| `f + g`、`f - g` | 和、差 | max(n, m) | O(n + m) |
| `f + c`、`c + f`、`f - c`、`c - f` | c を定数とした和、差 | max(n, 1) | O(n + 1) |
| `f * g` | 畳み込み | どちらかが空なら 0、それ以外は n+m−1 | O((n + m) log(n + m + 2)) |
| `f * c`、`c * f` | 各係数を c 倍 | n | O(n + 1) |
| `f / c` | 各係数を c で除算 | n | O(n + 1) |
| `c / f` | `c * f.inv(n)` | n | O(n log(n + 2)) |
| `f / g` | 形式的冪級数としての商 | 下記 | O(m + n log(n + 2)) |

スカラーでの除算には c の逆元が必要です。`c / f` の制約は [inv](#inv) と同じです。

複合代入演算子 `+=`、`-=`、`*=`、`/=` は左辺を更新し、その参照を返します。スカラーの `+=` と `-=` は O(1) です。

### 級数としての除算

```cpp
FPS q = f / g;
```

g の最初の非零係数の添字を v とします。f と g の両方から次数 v の単項式をくくり出し、その商を先頭 max(0, n−v) 係数まで求めます。

**制約**

- g は非零。
- f の次数 v 未満の係数はすべて 0。
- g の最初の非零係数は可逆。

多項式の商と余りを求める場合は [poly_div](#poly_div--poly_quotient--poly_modulo) を使います。

## 逆元・対数・指数・累乗

各演算の `deg` は求める低次の係数数です。既定値は -1 です。以下の計算量では d を、`deg == -1` なら n、それ以外なら deg とします。

**共通の制約**：f は非空。deg は -1 または非負整数。積分で割る整数は法の下で可逆であること（log、exp、pow）。

### inv

```cpp
FPS inv(int deg = -1) const;
```

形式的冪級数の逆元を先頭 d 係数まで返します。

**制約**：定数項が可逆。

**計算量**：O(1 + d log(d + 2))。

### log

```cpp
FPS log(int deg = -1) const;
```

形式的冪級数の対数を返します。微分と逆元の積を積分して求めます。

**戻り値の長さ**

| 条件 | 長さ |
| --- | --- |
| deg を省略、または -1 | 2n−1 |
| deg を指定し、n が2以上 | deg |
| deg を指定し、n が1 | min(1, deg) |

例えば `FPS{1}.log(5)` は `{0}` です。

**制約**：定数項が 1。切り詰め前の積分で使うすべての分母が可逆であること。

**計算量**：O((n + d) log(n + d + 2))。

### exp

```cpp
FPS exp(int deg = -1) const;
```

形式的冪級数の指数を先頭 d 係数まで返します。

**制約**：定数項が 0。

**計算量**：O(1 + d log(d + 2))。

### pow

```cpp
FPS pow(long long k, int deg = -1) const;
```

f の k 乗を先頭 d 係数まで返します。k が0なら定数1を長さ d に調整した係数列です。

**制約**：k は非負。累乗の計算で逆元を求める場合、最初の非零係数は可逆であること。

**計算量**：O(n + d log(d + 2) + log(k + 2))。

## diff

```cpp
FPS diff() const;
```

微分を返します。長さは max(0, n−1) です。

**計算量**：O(n + 1)。

## integral

```cpp
FPS integral() const;
```

積分定数を 0 とした積分を返します。長さは n+1 です。

**制約**：1 から n までの整数がすべて法の下で可逆。

**計算量**：O(n + 1)。

## poly_div / poly_quotient / poly_modulo

```cpp
pair<FPS, FPS> poly_div(FPS g) const;
FPS poly_quotient(const FPS& g) const;
FPS poly_modulo(const FPS& g) const;
```

多項式として f を g で割ります。

| API | 戻り値 |
| --- | --- |
| `poly_div(g)` | 商、余りの組 |
| `poly_quotient(g)` | 商 |
| `poly_modulo(g)` | 余り |

| 条件 | 商の長さ | 余りの長さ |
| --- | --- | --- |
| n が m 未満 | 0 | n（元の f） |
| n が m 以上 | n−m+1 | m−1 |

**制約**：g は非空で、末尾に可逆な最高次係数を持つこと。

**計算量**：n が m 未満なら O(n + m)、それ以外は O(n log(n + 2))。

## multipoint_evaluation

```cpp
vector<mint> multipoint_evaluation(const vector<mint>& xs) const;
```

各点での多項式の値 f(xs[i]) を入力順に返します。評価点の重複を許します。空の係数列はすべての点で 0 です。

**計算量**：評価点数を m として O(n log(n + 2) + m log²(m + 2))。

## weighted_power_sum

```cpp
FPS weighted_power_sum(const vector<mint>& as, const vector<mint>& cs, int n = -1);
```

as[i]`、$c_i=# FPS

形式的冪級数と多項式を係数列として扱います。添字 `i` は次数 `i` の係数です。

## インクルード

```cpp
#include <bits/stdc++.h>
#include <atcoder/convolution>
using namespace std;
using atcoder::convolution;
using mint = atcoder::modint998244353;
#include "FPS.hpp"
```

## 基本的な使い方

```cpp
FPS f{1, -1};             // 1 - x
FPS g = f.inv(4);         // {1, 1, 1, 1}
FPS p{1, 2, 1};           // 1 + 2x + x^2
auto [q, r] = p.poly_div(FPS{1, 1}); // q = {1, 1}, r = {0}
```

## 共通仕様

- 係数は低次から順に格納します。係数列の範囲外は 0 とみなします。
- 長さには末尾の 0 も含みます。以下、`n = f.size()`、`m = g.size()` とします。
- `FPS` は `vector<mint>` を公開継承しており、`f[i]`、`size()`、`resize()` などを使えます。
- 係数数と内部計算の長さは `int` の範囲内です。
- 計算量は係数の演算を定数時間としたものです。

**係数型の制約**

ヘッダを読み込む前に `mint` を定義します。AC Libraryの畳み込みに対応する静的 modint を使います。法を素数 p、畳み込みに渡す空でない係数列の長さを a、b とすると、a+b−1 以上の最小の2冪が p−1 を割り切ることが必要です。各演算の内部で行う畳み込みにもこの制約が適用されます。

[AC Library の Convolution](https://atcoder.github.io/ac-library/production/document_ja/convolution.html)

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

| 構築式 | 結果 |
| --- | --- |
| `FPS()` | 空の係数列 |
| `FPS(n)` | 長さ n の零列 |
| `FPS(c)`（c は mint） | 定数 c（長さ1） |
| `FPS(v)` | v の各要素を係数にする |
| `FPS(first, last)` | イテレータ範囲の各要素を係数にする |
| `FPS{a, b, ...}` | 定数項から順に a、b、… を格納 |

例えば `FPS(3)` は `{0, 0, 0}`、`FPS{3}` は `{3}` です。

**制約**：長さ n は非負。配列・範囲の要素は `mint` に変換可能であること。

**計算量**：生成する係数数に比例します。イテレータ範囲の構築では範囲の走査時間も含みます。

## 四則演算

`f`、`g` は FPS、`c` は mint です。

| 式 | 結果 | 長さ | 計算量 |
| --- | --- | --- | --- |
| `f + g`、`f - g` | 和、差 | max(n, m) | O(n + m) |
| `f + c`、`c + f`、`f - c`、`c - f` | c を定数とした和、差 | max(n, 1) | O(n + 1) |
| `f * g` | 畳み込み | どちらかが空なら 0、それ以外は n+m−1 | O((n + m) log(n + m + 2)) |
| `f * c`、`c * f` | 各係数を c 倍 | n | O(n + 1) |
| `f / c` | 各係数を c で除算 | n | O(n + 1) |
| `c / f` | `c * f.inv(n)` | n | O(n log(n + 2)) |
| `f / g` | 形式的冪級数としての商 | 下記 | O(m + n log(n + 2)) |

スカラーでの除算には c の逆元が必要です。`c / f` の制約は [inv](#inv) と同じです。

複合代入演算子 `+=`、`-=`、`*=`、`/=` は左辺を更新し、その参照を返します。スカラーの `+=` と `-=` は O(1) です。

### 級数としての除算

```cpp
FPS q = f / g;
```

g の最初の非零係数の添字を v とします。f と g の両方から次数 v の単項式をくくり出し、その商を先頭 max(0, n−v) 係数まで求めます。

**制約**

- g は非零。
- f の次数 v 未満の係数はすべて 0。
- g の最初の非零係数は可逆。

多項式の商と余りを求める場合は [poly_div](#poly_div--poly_quotient--poly_modulo) を使います。

## 逆元・対数・指数・累乗

各演算の `deg` は求める低次の係数数です。既定値は -1 です。以下の計算量では d を、`deg == -1` なら n、それ以外なら deg とします。

**共通の制約**：f は非空。deg は -1 または非負整数。積分で割る整数は法の下で可逆であること（log、exp、pow）。

### inv

```cpp
FPS inv(int deg = -1) const;
```

形式的冪級数の逆元を先頭 d 係数まで返します。

**制約**：定数項が可逆。

**計算量**：O(1 + d log(d + 2))。

### log

```cpp
FPS log(int deg = -1) const;
```

形式的冪級数の対数を返します。微分と逆元の積を積分して求めます。

**戻り値の長さ**

| 条件 | 長さ |
| --- | --- |
| deg を省略、または -1 | 2n−1 |
| deg を指定し、n が2以上 | deg |
| deg を指定し、n が1 | min(1, deg) |

例えば `FPS{1}.log(5)` は `{0}` です。

**制約**：定数項が 1。切り詰め前の積分で使うすべての分母が可逆であること。

**計算量**：O((n + d) log(n + d + 2))。

### exp

```cpp
FPS exp(int deg = -1) const;
```

形式的冪級数の指数を先頭 d 係数まで返します。

**制約**：定数項が 0。

**計算量**：O(1 + d log(d + 2))。

### pow

```cpp
FPS pow(long long k, int deg = -1) const;
```

f の k 乗を先頭 d 係数まで返します。k が0なら定数1を長さ d に調整した係数列です。

**制約**：k は非負。累乗の計算で逆元を求める場合、最初の非零係数は可逆であること。

**計算量**：O(n + d log(d + 2) + log(k + 2))。

## diff

```cpp
FPS diff() const;
```

微分を返します。長さは max(0, n−1) です。

**計算量**：O(n + 1)。

## integral

```cpp
FPS integral() const;
```

積分定数を 0 とした積分を返します。長さは n+1 です。

**制約**：1 から n までの整数がすべて法の下で可逆。

**計算量**：O(n + 1)。

## poly_div / poly_quotient / poly_modulo

```cpp
pair<FPS, FPS> poly_div(FPS g) const;
FPS poly_quotient(const FPS& g) const;
FPS poly_modulo(const FPS& g) const;
```

多項式として f を g で割ります。

| API | 戻り値 |
| --- | --- |
| `poly_div(g)` | 商、余りの組 |
| `poly_quotient(g)` | 商 |
| `poly_modulo(g)` | 余り |

| 条件 | 商の長さ | 余りの長さ |
| --- | --- | --- |
| n が m 未満 | 0 | n（元の f） |
| n が m 以上 | n−m+1 | m−1 |

**制約**：g は非空で、末尾に可逆な最高次係数を持つこと。

**計算量**：n が m 未満なら O(n + m)、それ以外は O(n log(n + 2))。

## multipoint_evaluation

```cpp
vector<mint> multipoint_evaluation(const vector<mint>& xs) const;
```

各点での多項式の値 f(xs[i]) を入力順に返します。評価点の重複を許します。空の係数列はすべての点で 0 です。

**計算量**：評価点数を m として O(n log(n + 2) + m log²(m + 2))。

## weighted_power_sum

```cpp
FPS weighted_power_sum(const vector<mint>& as, const vector<mint>& cs, int n = -1);
```

cs[i]` とします。各点の $k$ 乗の重み付き和を次数 $k$ の係数とする級数 $F(x)$ を求めます。0乗は1とします。

$$
F(x)=\sum_{k\geq 0}\left(\sum_{i=0}^{m-1}c_i a_i^k\right)x^k
=\sum_{i=0}^{m-1}\frac{c_i}{1-a_i x}
$$

**戻り値**：点数 m が0なら空列。それ以外では n を指定した場合は先頭 n 係数、既定値 -1 の場合は先頭 m+1 係数。

**制約**

- `as.size() == cs.size()`。
- n は -1 または非負整数。

**計算量**：$O(n\log(n+2)+m\log^2(m+2))$。ここで $n$ は実際に求める係数数です。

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
