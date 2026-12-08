# exdsu

Union-Find に、連結成分ごとの集約値と頂点間のポテンシャル差を求める機能を加えたデータ構造です。集約とポテンシャルは個別に有効にできます。

## インクルード

```cpp
#include "exdsu.hpp"
```

C++20以降で使用します。

## 基本的な使い方

| 用途 | 構築式 |
| --- | --- |
| 通常の Union-Find | `atcoder::exdsu<> d(n)` |
| 成分の集約（全頂点の初期値 e()） | `atcoder::exdsu d(n, op, e)` |
| 成分の集約（初期値を指定） | `atcoder::exdsu d(init, op, e)` |
| ポテンシャル付き Union-Find | `atcoder::exdsu d(n, atcoder::potential<long long>())` |
| 集約とポテンシャル | `atcoder::exdsu d(init, op, e, pot)` |

## 共通仕様

`atcoder::exdsu<S, P, Op, E, Add, Neg, Zero>` の S は集約値、P はポテンシャルの型です。各型の既定値 `std::nullptr_t` は対応する機能を無効にします。集約・ポテンシャル専用の操作は対応する機能を有効にした型で利用できます（無効な型で呼び出すとコンパイル時エラー）。

- n：要素数。
- 頂点番号：0 以上 n 未満。
- α(n)：逆 Ackermann 関数。
- 以下の計算量は値のコピー・演算を定数時間とします。

## コンストラクタ

```cpp
atcoder::exdsu<> d;
atcoder::exdsu<> d(n);
atcoder::exdsu d(n, op, e);
atcoder::exdsu d(init, op, e);
atcoder::exdsu d(n, pot);
atcoder::exdsu d(n, op, e, pot);
atcoder::exdsu d(init, op, e, pot);
```

各頂点を単独の連結成分として初期化します。引数なしでは空です。

| 機能 | 初期値 |
| --- | --- |
| 集約（n を指定） | 全頂点 e() |
| 集約（init を指定） | 頂点 i の集約値 init[i] |
| ポテンシャル | 各頂点の代表元を基準に零元 |

**制約**：n は非負。init を渡す場合は長さが int の範囲内。

**計算量**：時間・空間ともに O(n + 1)。

## 連結成分の操作

| シグネチャ | 動作・戻り値 |
| --- | --- |
| `int leader(int a)` | a が属する成分の代表元 |
| `bool same(int a, int b)` | 両頂点が同じ成分に属するか |
| `int size(int a)` | a が属する成分の頂点数 |
| `int merge(int a, int b)` | 成分を結合し、結合後の代表元を返す |
| `std::vector<std::vector<int>> groups()` | 成分ごとの頂点列。成分は代表元の昇順、各成分内は頂点番号の昇順 |

ポテンシャルが有効な場合の2引数 merge は、ポテンシャル差を零元として結合します。

**計算量**：groups は O(n α(n) + 1)、その他は償却 O(α(n))。

## 成分の集約

成分ごとに集約値を保持し、成分の結合時に op で集約します。

```cpp
auto op = std::plus<int>{};
auto e = [] { return 0; };
atcoder::exdsu d(std::vector<int>{10, 20, 30}, op, e);
d.merge(0, 1);
assert(d.get(0) == 30);
assert(d.apply(1, 5) == 35);
```

### 集約演算

```cpp
S op(const S& a, const S& b);
S e();
```

op は結合的な二項演算、e はその単位元を返す関数です。第1引数に結果を書き込む `void op(S&, S&)` の形式も使えます。

非可換演算の場合、成分の集約値は結合順と親になる成分に依存します。

### get / apply

```cpp
decltype(auto) get(int a);
template <class T> S apply(int a, T&& val);
```

| API | 動作・戻り値 |
| --- | --- |
| get(a) | a が属する成分の集約値への参照 |
| apply(a, val) | 現在の集約値と S(val) をこの順で op に渡して更新し、更新後の値を返す |

**制約**：集約機能が有効。apply に渡す値は S に構築可能。

**計算量**：償却 O(α(n))。

## ポテンシャル付き Union-Find

同じ成分に属する頂点 a、b のポテンシャル差を管理します。

```cpp
atcoder::exdsu d(3, atcoder::potential<long long>());
d.merge(0, 1, 5);
d.merge(1, 2, 7);
assert(d.diff(0, 2) == 12);
```

### potential（演算の指定）

```cpp
// 既定の演算
auto pot = atcoder::potential<P>();
// 演算を指定する場合
auto custom_pot = atcoder::potential<P>(add, neg, zero);
```

ポテンシャルの型 P は可換加法群とします。add は加法、neg は加法逆元、zero は零元を返す関数です。演算を省略した場合は `std::plus<P>`、`std::negate<P>`、`P{}` を使います。

### potential / diff

```cpp
P potential(int a);
P diff(int a, int b);
```

| API | 戻り値 |
| --- | --- |
| potential(a) | a の代表元を基準とした a のポテンシャル |
| diff(a, b) | potential(b) − potential(a) |

**制約**：ポテンシャル機能が有効。diff の a、b は同じ成分に属すること。

**計算量**：償却 O(α(n))。

### merge（ポテンシャル差の指定）

```cpp
int merge(int a, int b, const P& w);
```

異なる成分を結合し、diff(a, b) が w となるようにポテンシャルを設定します。

**戻り値**：結合後の代表元。すでに同じ成分に属する場合は、現在の代表元を返し、ポテンシャル差を維持します。

既存の関係との整合性は、同じ成分に属することを確認した上で `diff(a, b) == w` により判定します。

**制約**：ポテンシャル機能が有効。

**計算量**：償却 O(α(n))。

## 使用例

```cpp
#include <cassert>
#include <functional>
#include <vector>
#include "exdsu.hpp"

int main() {
    auto sum = std::plus<int>{};
    auto zero = [] { return 0; };
    atcoder::exdsu d(std::vector<int>{10, 20, 30}, sum, zero,
                    atcoder::potential<long long>());

    d.merge(0, 1, 5);
    d.merge(1, 2, 7);
    assert(d.get(0) == 60);
    assert(d.diff(0, 2) == 12);
    assert(d.apply(2, 3) == 63);
}
```
