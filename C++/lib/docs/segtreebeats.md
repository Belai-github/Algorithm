# segtree_beats

区間更新と区間集約を扱うセグメント木です。区間の集約値だけで更新結果を求められない場合は、区間を分割して更新します。区間 chmin・chmax・加算・区間和などに使えます。

## インクルード

```cpp
#include "segtreebeats.hpp"
```

AC Library の `atcoder/internal_bit` に依存します。`atcoder/lazysegtree` と併用できます。

実用的な集約型と更新型の定義は [typical_nodes](typical_nodes.md) にあります。

## 共通仕様

### 型と演算

```cpp
atcoder::segtree_beats<S, op, e, F, mapping, composition, id> seg;
```

| パラメータ | 意味 |
| --- | --- |
| S | 区間の集約値の型 |
| F | 更新の型 |
| `S op(S a, S b)` | 左右の区間の集約値をこの順に結合 |
| `S e()` | op の単位元 |
| `S mapping(F f, S x)` | 区間に f を適用した集約値 |
| `F composition(F f, F g)` | g の後に f を適用する更新 |
| `F id()` | 恒等更新 |

op と e はモノイドを定めます。更新は各要素に適用する写像とし、composition は写像の合成、id は恒等写像を表します。

### fail（更新結果の判定）

S は真偽値として読めるメンバ `fail` を持ちます。mapping は次の2種類の結果を返します。

| fail | 意味 |
| --- | --- |
| false | 区間の更新後の正しい集約値を得た |
| true | 集約値だけでは更新結果を求められないため、子へ更新を伝播する |

**制約**

- 葉と空区間に対する mapping は常に成功する。
- 空区間に更新を適用した結果は空区間。
- e、op、成功した mapping の結果は fail が偽。
- 構築時の各要素および set に渡す値は有効な葉の集約値。

### 添字と計算量の表記

n は配列の長さ、添字は 0 始まり、区間は半開区間 `[l, r)` です。点は `0 <= p < n`、区間は `0 <= l <= r <= n` を満たします。

各演算を定数時間としたとき、all_prod は O(1)、その他の操作は O(log(n + 2) + k) です。k は更新失敗により子に処理を降ろした内部ノードの回数で、保留した更新の伝播も含みます。更新列全体の償却計算量は S、F、mapping の設計に依存します。

## コンストラクタ

```cpp
atcoder::segtree_beats<S, op, e, F, mapping, composition, id> seg;
atcoder::segtree_beats<S, op, e, F, mapping, composition, id> seg(n);
atcoder::segtree_beats<S, op, e, F, mapping, composition, id> seg(v);
```

| 引数 | 初期状態 |
| --- | --- |
| なし | 空列 |
| n | e() を n 個持つ列 |
| v | v の要素を持つ列 |

**制約**：n は非負。n 以上の最小の2冪を2倍した値が int の範囲内。v を指定する場合は n = v.size()。

**計算量**：時間・空間ともに O(n + 1)。

## set / get

```cpp
void set(int p, S x);
S get(int p);
```

set は添字 p の要素を x に置き換えます。get は添字 p の要素を返します。

**制約**：`0 <= p < n`。

**計算量**：O(log(n + 2) + k)。

## prod / all_prod

```cpp
S prod(int l, int r);
S all_prod();
```

prod は半開区間 `[l, r)` の集約値、all_prod は配列全体の集約値を返します。集約順は左から右です。空区間の集約値は e() です。

**制約**：`0 <= l <= r <= n`。

**計算量**：prod は O(log(n + 2) + k)、all_prod は O(1)。

## apply

```cpp
void apply(int p, F f);
void apply(int l, int r, F f);
```

2引数版は添字 p の要素、3引数版は半開区間 `[l, r)` の各要素に更新 f を適用します。

**制約**：`0 <= p < n`、または `0 <= l <= r <= n`。

**計算量**：O(log(n + 2) + k)。

## max_right / min_left

```cpp
template <bool (*g)(S)> int max_right(int l);
template <class G> int max_right(int l, G g);
template <bool (*g)(S)> int min_left(int r);
template <class G> int min_left(int r, G g);
```

区間の集約値を判定する関数 g を用いて、区間の端点を探索します。g が区間の拡張に対して単調な場合、次の端点を返します。

| API | 戻り値 |
| --- | --- |
| max_right(l, g) | g(prod(l, r)) が真となる最大の r |
| min_left(r, g) | g(prod(l, r)) が真となる最小の l |

**制約**

- 指定する端点は 0 以上 n 以下。
- g(e()) は真。
- g は同じ入力に同じ結果を返す。

**計算量**：O(log(n + 2) + k)。

## 使用例

[typical_nodes](typical_nodes.md) の RChminChmaxRS を用いて、区間 chmin・chmax・加算・区間和を実行できます。
