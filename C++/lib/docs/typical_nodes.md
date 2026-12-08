# typical_nodes

セグメント木の集約値、遅延更新、木の構築式を収録したコード片です。`typical_nodes.hpp` には同名の `seg` の宣言が複数あり、入力長 `N` や配列 `vec` も呼び出し側の変数を想定しています。使う定義と構築式を選んでコピーします。

| 型 | 操作 | 対応する木 |
| --- | --- | --- |
| `RMin` | 区間最小値。単位元は `LINF` | `atcoder::segtree` |
| `RMax` | 区間最大値。単位元は `-LINF` | `atcoder::segtree` |
| `RMinMax` | 区間最小値と最大値。`S::min`、`S::max` で参照 | `atcoder::segtree` |
| `RSum` | 区間和。単位元は 0 | `atcoder::segtree` |
| `RAddRSum` | 区間加算と区間和。`S::val` が総和、`S::len` が要素数 | `atcoder::lazy_segtree` |
| `RChminChmaxRS` | 区間の上限・下限の適用、区間加算と区間和。`S::sum` が総和 | `atcoder::segtree_beats` |

`RMinMax::from`、`RAddRSum::from`、`RChminChmaxRS::from` は `vector<long long>` の各要素を葉用の `S` に変換します。計算量は O(n) です。`RAddRSum` で長さ `n` の 0 列を作る場合は、`S(0)` を `n` 個渡します。`e()` は長さ 0 の空区間の値です。

`RChminChmaxRS::F::chmin(x)`、`F::chmax(x)`、`F::add(x)` はそれぞれ上限、下限、加算の更新を作ります。`F(lb, ub, bias)` は各値を `[lb, ub]` に収めてから `bias` を加えます。`lo`、`hi` は最小値・最大値、`lo2`、`hi2` はそれぞれ異なる値の中で 2 番目の最小値・最大値です。実際の値は番兵 `-LINF`、`LINF` の間に収め、更新の合成、集約、番兵を含む途中の整数演算が表現範囲に収まるようにします。

選んだ型に応じて ACL または [segtree_beats](segtreebeats.md) を読み込み、`LINF`、`ll`、標準ライブラリ名を用意します。[共通テンプレートの仕様書](../template/README.md)

区間の上限・下限と区間和を扱う実装の参考資料は [Range Chmin Chmax Add Range Sum](https://rsm9.hatenablog.com/entry/2021/02/01/220408#Library-Checker-Range-Chmin-Chmax-Add-Range-Sum) です。
