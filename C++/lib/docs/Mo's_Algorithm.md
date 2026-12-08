# Mo's Algorithm

区間クエリを先にまとめて受け取り、端点を移動しながら処理します。要素を追加・削除して区間の集計値を更新できるときに使います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Mo's_Algorithm.hpp"
```

このヘッダは `HilbertOrder.hpp` を読み込みます。同じ翻訳単位で使う場合は `Mo's_Algorithm.hpp` から読み込んでください。[HilbertOrder の仕様書](HilbertOrder.md)

## コンストラクタ

```cpp
explicit Mo(const vector<pair<int, int>>& queries,
            bool zero_based = false, int log = 25);
```

既定では `queries` の各要素を 1 始まりの閉区間 `[l, r]` として受け取ります。`zero_based == true` なら 0 始まりの半開区間 `[l, r)` を渡します。内部ではすべて 0 始まりの半開区間です。`n` はクエリ数で、`q` は処理順に並べた `Query{l, r, idx, ord}` の列です。`idx` は入力順の 0 始まりの添字です。

区間は配列の範囲に収めます。`log` は 0 以上 31 以下です。処理順を決める際、内部の各端点に 0 以上 9999 以下のオフセットを加えます。どのオフセットでも加算結果が `int` に収まり、2 の `log` 乗未満となるように指定してください。

計算量はクエリ数 `Q` に対して O(Q(log + log(Q + 2) + 1)) です。

## solve

```cpp
template <class AL, class AR, class EL, class ER, class O>
void solve(const AL& add_left, const AR& add_right,
           const EL& erase_left, const ER& erase_right, const O& out);

template <class A, class E, class O>
void solve(const A& add, const E& erase, const O& out);
```

現在区間を `[0, 0)` から移動します。追加・削除関数は移動した要素の添字を 0 始まりで受け取ります。左右で同じ操作が使える場合は 3 引数版を使えます。各区間に到達したときに `out(idx)` を呼ぶので、入力順の答えが必要なら添字 `idx` に結果を保存します。`solve` を呼ぶ前に外部の集計状態を空区間に対応させてください。

端点の移動回数を `D` とすると、コールバックを定数時間とした計算量は O(Q + D) です。
