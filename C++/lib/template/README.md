# 共通テンプレート

競技プログラミング用の型名、定数、入出力、補助関数を定義するヘッダ群です。C++20 以降では以下の順で読み込めます。必要なヘッダだけ使う場合も、そのヘッダが参照する型名や定数を先に定義してください。

```cpp
#include <bits/stdc++.h>
#include <atcoder/modint>
#include "template/abbreviation.hpp"
#include "template/constexpr.hpp"
#include "template/pair_overload.hpp"
#include "template/iostream_overload.hpp"
#include "template/util_func.hpp"
#include "template/preprocessor.hpp"
```

## 基本的な使い方

```cpp
int N;
cin >> N;
vl A(N);
cin >> A;
sort(all(A));
cout << A << el;
```

## abbreviation.hpp

`std` と `atcoder` の名前を非修飾で使えるようにし、以下の型名を定義します。

| 名前 | 型 |
| --- | --- |
| `ll`、`ull` | `long long`、`unsigned long long` |
| `V<T>`、`VV<T>` | `vector<T>`、`vector<vector<T>>` |
| `vi`、`vl`、`vd`、`vs`、`vc`、`vb` | 順に `int`、`long long`、`double`、`string`、`char`、`bool` の `vector` |
| `vvi`、`vvl`、`vvc` | 順に `int`、`long long`、`char` の二次元 `vector` |
| `matrix<T,H,W>`、`tensor<T,D,H,W>` | 大きさがそれぞれ H × W、D × H × W の入れ子の `array` |
| `si`、`sl`、`mi`、`ml` | `int`、`long long` の集合と多重集合 |
| `minpq<T>` | 最小の要素を先頭にする優先度付きキュー |
| `mint`、`vm`、`vvm` | modint と、その一次元・二次元 `vector` |

`mint` は既定で `atcoder::modint998244353` です。先に `USE_DYNAMIC_MOD` を定義すると `atcoder::modint` になり、使用前に `mint::set_mod(m)` で法を設定します。

## constexpr.hpp

`INF`、`LINF` はそれぞれ `int`、`long long` の番兵用の正定数です。`EPS` は `1e-8`、`MOD` は `998244353` です。`el` と `spa` は改行と空白の文字です。`ascii_lowercase`、`ascii_uppercase` は英小文字・英大文字をアルファベット順に並べた `string_view` です。

`DIR4`、`DIR8`、`DIR_KNIGHT` はそれぞれ上下左右、斜めを含む 8 近傍、チェスのナイトの移動を表す差分の配列です。

## pair_overload.hpp

`pair<T, U>` の加減算と積を成分ごとに行います。`+`、`-`、`*` と対応する複合代入、単項 `-` を使えます。スカラーとの積は左右どちらの順でも指定できます。`dot(a, b)` は 2 成分の積の和を返します。

`pl`、`pi` はそれぞれ `pair<long long, long long>`、`pair<int, int>`、`vp` は `vector<pl>` です。

**使用例**

```cpp
pl a{2, 3}, b{4, 5};
auto c = a + b;   // (6, 8)
auto d = 2LL * a; // (4, 6)
ll x = dot(a, b); // 23
```

## iostream_overload.hpp

`pair`、`tuple`、`array`、`vector` の入出力と、`set`、`unordered_set`、`map`、`unordered_map` の出力を定義します。`vector` への入力では、先に読み込む要素数まで配列を確保します。`vector<bool>` には入力オーバーロードを使用できません。

`cout` への出力では要素を空白で区切ります。マップはキーと値を空白で区切り、各組を改行で区切ります。他のストリームでは括弧やコンマを付けます。ハッシュコンテナの出力順はイテレータの走査順です。

modint への入力は静的 modint で `int`、動的 modint で `long long` を読み、出力は `val()` を表示します。どちらも入力値が対応する整数型に収まる必要があります。

`is >> zip(a, b, ...)` は配列の同じ添字にある要素を引数順に読み、次の添字に進みます。引数には少なくとも 1 本の `vector` を渡し、すべて同じ長さに揃えます。いずれの入出力も、処理する要素の入出力に必要な時間に比例します。

**使用例**

```cpp
vl x(N), y(N);
cin >> zip(x, y); // x[0], y[0], x[1], y[1], ...
cout << x << el;
```

## util_func.hpp

| シグネチャ | 結果 |
| --- | --- |
| `bool yn(bool b)` | `b` が真なら `Yes`、偽なら `No` を改行付きで出力し、`b` を返す |
| `template <class T> bool chmax(T& a, const T& b)` | `a < b` のとき `a = b` とし、更新できた場合に真を返す |
| `template <class T> bool chmin(T& a, const T& b)` | `a > b` のとき `a = b` とし、更新できた場合に真を返す |
| `constexpr int popcnt(T x) noexcept` | 1 ビットの個数 |
| `constexpr int bitwid(T x) noexcept` | 値を表す最小のビット幅。0 のとき 0 |
| `constexpr int ctz(T x) noexcept` | 下位から連続する 0 ビットの個数。0 のとき対応する符号なし型のビット数 |

ビット関数は `bool` を除く標準の整数型を受け取り、対応する符号なし整数として計算します。入出力、比較、代入を定数時間としたとき、表の各操作は O(1) です。

### scanl

```cpp
template <class T, class Op = std::plus<>>
std::vector<T> scanl(const std::vector<T>& a, Op op = {},
                     T e = scan_identity<T, Op>::value());
```

先頭に初期値 `e` を置き、左から `s[i + 1] = op(s[i], a[i])` と計算した長さ `a.size() + 1` の列を返します。単位元の既定値は `plus`、`multiplies`、`bit_and`、`bit_or`、`bit_xor` に定義されています。`bool` では `logical_and` と `logical_or` にも定義されています。ほかの演算を使う場合は初期値を指定します。計算量は要素数に比例します。

```cpp
std::vector<long long> a{2, 3, 4};
auto sum = scanl(a);                          // {0, 2, 5, 9}
auto prod = scanl(a, std::multiplies<>{});     // {1, 2, 6, 24}
auto prefix_xor = scanl(a, std::bit_xor<>{});  // {0, 2, 1, 5}
auto mx = scanl(a, [](long long x, long long y) { return std::max(x, y); },
                std::numeric_limits<long long>::lowest());
```

## preprocessor.hpp

| マクロ | 展開の用途 |
| --- | --- |
| `all(v)`、`rall(v)`、`call(v)` | 通常、逆方向、読み取り専用の始端・終端を渡す |
| `each(i, v)`、`each2(x, y, v)` | 要素を値で取り出す範囲ループ。後者は 2 要素に分解 |
| `rep(i, n)`、`repr(i, n)` | `[0, n)` の整数を昇順、降順に走査 |
| `reg(i, l, r)`、`regr(i, l, r)` | `[l, r)` の整数を昇順、降順に走査 |
| `Yes`、`No`、`fls`、`debug(x)` | 改行付きの応答、標準出力のフラッシュ、式と値の標準エラー出力 |
| `eps`、`Equals(a, b)` | 許容幅 `1e-10` と、絶対差がその幅未満かの判定 |
| `MAX(x)`、`MIN(x)` | 空でない範囲の最大値、最小値。計算量は要素数に比例 |
| `BIT(n)` | `1LL << n`。`0 <= n < 63` でビットマスクを作る |
| `between(l, k, r)` | `l <= k && k < r` の判定 |

マクロは同じ引数を複数回評価することがあります。`MAX`、`MIN`、`between` の引数には評価順や回数で結果が変わる式を避けます。

**使用例**

```cpp
sort(all(A));
ll sum = 0;
rep(i, A.size()) sum += A[i];
yn(sum > 0);
```
