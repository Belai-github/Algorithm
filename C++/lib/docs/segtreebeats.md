# segtree_beats

区間の集約と一括更新を扱うセグメント木です。ある区間の集約値だけでは更新結果を計算できない場合、その区間を分割して更新します。たとえば、各要素を上限で切り詰めた後の区間和を求める用途に使えます。

```cpp
#include "segtreebeats.hpp"
```

ヘッダは AC Library の `atcoder/internal_bit` に依存します。インクルードガードが ACL の `atcoder/lazysegtree` と共通のため、同じ翻訳単位では先に読み込んだ方だけが定義されます。

## コンストラクタ

```cpp
atcoder::segtree_beats<S, op, e, F, mapping, composition, id> seg;
atcoder::segtree_beats<S, op, e, F, mapping, composition, id> seg(n);
atcoder::segtree_beats<S, op, e, F, mapping, composition, id> seg(v);
```

引数なしでは空、`n` を渡すと `e()` を `n` 個持つ列、`v` を渡すとその要素を持つ列を作ります。`n` は非負とし、`n` 以上の最小の 2 冪を 2 倍した値が `int` に収まる必要があります。構築の時間と領域は O(n + 1) です。

| パラメータ | 要件 |
| --- | --- |
| `S` | 区間の集約値の型。真偽値として読めるメンバ `fail` を持つ |
| `S op(S a, S b)` | 隣接区間の集約値を左、右の順に受け取って結合する。結合則を満たす |
| `S e()` | `op` の単位元を返す |
| `F` | 各要素に適用する更新の型 |
| `S mapping(F f, S x)` | 区間全体に `f` を適用した集約値を返す。集約値だけで確定できないときは `fail` が真の値を返す |
| `F composition(F f, F g)` | `g` を適用してから `f` を適用する更新を返す |
| `F id()` | 恒等更新を返す |

`mapping` は葉と空区間に対して常に成功し、空区間を空のままにします。`e`、`op`、成功した `mapping` の結果は `fail` が偽である必要があります。上記のシグネチャは C++17 以降で使えます。C++14 の分岐では、`composition` と `id` の関数ポインタの戻り値型が `S` と宣言されているため、`S` と `F` が異なる通常の定義は C++17 以降で使ってください。

## 更新と集約

| シグネチャ | 結果 |
| --- | --- |
| `void set(int p, S x)` | 添字 `p` の要素を `x` に置き換える |
| `S get(int p)` | 添字 `p` の要素を返す |
| `S prod(int l, int r)` | 半開区間 `[l, r)` を左から結合する。空区間なら `e()` |
| `S all_prod()` | 全要素の集約値。空なら `e()` |
| `void apply(int p, F f)` | 添字 `p` の要素に更新 `f` を適用する |
| `void apply(int l, int r, F f)` | `[l, r)` の各要素に更新 `f` を適用する |

添字は 0 始まりです。点の制約は `0 <= p < n`、区間は `0 <= l <= r <= n` です。

## max_right / min_left

```cpp
template <bool (*g)(S)> int max_right(int l);
template <class G> int max_right(int l, G g);
template <bool (*g)(S)> int min_left(int r);
template <class G> int min_left(int r, G g);
```

`max_right` は `l` を固定して右端を、`min_left` は `r` を固定して左端を探索します。`g` が区間の拡張に対し単調なときは、集約値が `g` を満たす最長の区間の端点を返します。渡す端点は 0 以上 `n` 以下とし、`g(e())` は真で、同じ引数には同じ結果を返す必要があります。

## 計算量

指定した演算を定数時間とすると、`all_prod()` は O(1) です。ほかの操作の時間は O(log(n + 2) + k) です。`k` は更新が失敗して子へ処理を降ろした内部ノードの回数で、保留した更新を伝播する際も数えます。更新列全体の償却計算量は `S`、`F`、`mapping` の設計に依存します。

集約値と更新型の定義例は [typical_nodes.hpp の仕様書](typical_nodes.md) を参照してください。
