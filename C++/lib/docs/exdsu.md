# exdsu

Union-Find に連結成分ごとの集約と、頂点間のポテンシャル差を求める機能を加えたデータ構造です。二つの機能は個別に有効にできます。C++20 以降を使用します。

```cpp
#include "exdsu.hpp"
```

## コンストラクタ

`atcoder::exdsu<S, P, Op, E, Add, Neg, Zero>` の `S` は集約値、`P` はポテンシャルの型です。それぞれ既定の `std::nullptr_t` を指定すると、対応する機能が無効になります。

| 構築式 | 初期状態 |
| --- | --- |
| `atcoder::exdsu<> d(n)` | 通常の Union-Find |
| `atcoder::exdsu d(n, op, e)` | 各頂点の集約値が `e()` |
| `atcoder::exdsu d(init, op, e)` | 各頂点の集約値が `init[i]` |
| `atcoder::exdsu d(n, pot)` | ポテンシャル付き Union-Find |
| `atcoder::exdsu d(n, op, e, pot)`、`atcoder::exdsu d(init, op, e, pot)` | 集約とポテンシャルの両方を有効にする |

引数なしの構築では空集合を作ります。要素数は `0 <= n` とし、`init` を渡す場合は長さが `int` に収まるようにします。すべての頂点は最初、別々の連結成分に属し、ポテンシャルは各成分の根を基準に 0 です。構築にかかる時間と領域は O(n + 1) です。

集約では `e()` が単位元を返し、`op` は結合的な演算とします。`S op(const S&, const S&)` のように結果を返す形式と、`void op(S&, S&)` のように第1引数へ結果を書き込む形式を使えます。`op` が非可換の場合、集約値は結合順とどちらの成分が親になるかに依存します。

`pot` は `atcoder::potential<P>()`、または `atcoder::potential<P>(add, neg, zero)` の戻り値です。`add`、`neg`、`zero` はそれぞれポテンシャルの加法、加法逆元、零元を返します。ポテンシャルには可換加法群を使います。

## 連結成分の操作

| シグネチャ | 結果 |
| --- | --- |
| `int leader(int a)` | `a` が属する成分の代表元 |
| `bool same(int a, int b)` | 両頂点が同じ成分に属するか |
| `int size(int a)` | `a` が属する成分の頂点数 |
| `int merge(int a, int b)` | 成分を結合し、結合後の代表元を返す。ポテンシャルが有効なら重み 0 で結合 |
| `std::vector<std::vector<int>> groups()` | 成分ごとの頂点列。成分は代表元の昇順、各成分内は頂点番号の昇順 |

頂点番号は 0 以上 `n` 未満です。演算や値のコピーを定数時間とすると、各操作は償却 O(α(n)) です。`groups()` は O(n α(n) + 1) です。α は逆 Ackermann 関数です。

## 集約とポテンシャルの操作

| シグネチャ | 結果 |
| --- | --- |
| `decltype(auto) get(int a)` | `a` が属する成分の集約値を参照する |
| `template <class T> S apply(int a, T&& val)` | 現在の集約値と `S(val)` をこの順で `op` に渡し、更新後の集約値を返す |
| `P potential(int a)` | 代表元から見た `a` のポテンシャル |
| `P diff(int a, int b)` | 同じ成分に属する `a`、`b` について `potential(b) - potential(a)` |
| `int merge(int a, int b, const P& w)` | 異なる成分を `diff(a, b) == w` になるよう結合する。戻り値は結合後の代表元 |

すでに同じ成分に属する場合は現在の代表元を返します。その場合、重み付きの `merge` は矛盾の検出に使えないため、必要なら `diff(a, b)` と `w` を比較します。集約またはポテンシャルが無効なときに対応する操作を呼ぶと、コンパイル時エラーになります。

演算やコピーを定数時間とすると、各操作は償却 O(α(n)) です。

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
