# typical_nodes

セグメント木の用途別の集約型・更新型を収録したコード片です。[typical_nodes.hpp](../typical_nodes.hpp) から使う型の定義をコピーし、対応する構築式を使用します。

| 型 | 操作 | 対応する木 |
| --- | --- | --- |
| `RMin` | 区間最小値。単位元は `LINF` | `atcoder::segtree` |
| `RMax` | 区間最大値。単位元は `-LINF` | `atcoder::segtree` |
| `RMinMax` | 区間最小値と最大値。`S::min`、`S::max` で参照 | `atcoder::segtree` |
| `RSum` | 区間和。単位元は 0 | `atcoder::segtree` |
| `RAddRSum` | 区間加算と区間和。`S::val` が総和、`S::len` が要素数 | `atcoder::lazy_segtree` |
| `RChminChmaxRS` | 区間の上限・下限の適用、区間加算と区間和。`S::sum` が総和 | `atcoder::segtree_beats` |

## 構築方法

RMin、RMax、RSum の例（コピーした定義を使用）：

```cpp
atcoder::segtree<RMin::S, RMin::op, RMin::e> seg(vec);
```

RMinMax の例：

```cpp
atcoder::segtree<RMinMax::S, RMinMax::op, RMinMax::e> seg(RMinMax::from(vec));
```

RAddRSum の例：

```cpp
using D = RAddRSum;
atcoder::lazy_segtree<D::S, D::op, D::e, D::F,
                      D::mapping, D::composition, D::id> seg(D::from(vec));
```

RChminChmaxRS の例：

```cpp
using D = RChminChmaxRS;
atcoder::segtree_beats<D::S, D::op, D::e, D::F,
                      D::mapping, D::composition, D::id> seg(D::from(vec));
```

各例の vec は `vector<long long>` です。必要な定義を選んで使用します。

`RMinMax::from`、`RAddRSum::from`、`RChminChmaxRS::from` は `vector<long long>` の各要素を葉用の `S` に変換します。計算量は O(n) です。`RAddRSum` で長さ `n` の 0 列を作る場合は、`S(0)` を `n` 個渡します。`e()` は長さ 0 の空区間の値です。

## RChminChmaxRS の操作

| 更新 | 動作 |
| --- | --- |
| F::chmin(x) | 各値を x 以下にする |
| F::chmax(x) | 各値を x 以上にする |
| F::add(x) | 各値に x を加算 |
| F(lb, ub, bias) | 各値を [lb, ub] に収めてから bias を加算 |

S の lo、hi は最小値・最大値、lo2、hi2 は異なる値の中で2番目の最小値・最大値、sum は区間和です。

**制約**：実際の値は番兵 -LINF、LINF の間に収め、更新の合成・集約・番兵を含む途中の整数演算を表現範囲内に収めること。

## 依存関係

選んだ型に応じて ACL または [segtree_beats](segtreebeats.md) を読み込み、`LINF`、`ll`、標準ライブラリ名を用意します。[共通テンプレートの仕様書](../template/README.md)

区間の上限・下限と区間和を扱う実装の参考資料は [Range Chmin Chmax Add Range Sum](https://rsm9.hatenablog.com/entry/2021/02/01/220408#Library-Checker-Range-Chmin-Chmax-Add-Range-Sum) です。
