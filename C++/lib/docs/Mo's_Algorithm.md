# Mo's Algorithm

区間クエリを先にまとめて受け取り、端点を移動しながら処理します。要素を追加・削除して区間の集計値を更新できるときに使います。

## インクルード

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Mo's_Algorithm.hpp"
```

依存先：[HilbertOrder](HilbertOrder.md)。

## コンストラクタ

```cpp
explicit Mo(const vector<pair<int, int>>& queries,
            bool zero_based = false, int log = 25);
```

区間クエリを受け取り、Hilbert順で処理順を決めます。

| zero_based | queries の各要素 |
| --- | --- |
| false（既定） | 1-indexed の閉区間 [l, r] |
| true | 0-indexed の半開区間 [l, r) |

内部の区間は0-indexedの半開区間です。n はクエリ数、q は処理順に並べた Query の列です。Query の l、r は区間の端点、idx は入力順の0-indexedの添字、ord は処理順を決める値です。

**制約**

- 区間は配列の範囲内。
- log は0以上31以下。
- 処理順の計算では各端点に0以上9999以下のランダムなオフセットを加えます。任意のオフセットに対して加算結果が int の範囲内、かつ2の log 乗未満となること。

**計算量**：クエリ数 Q に対して O(Q(log + log(Q + 2) + 1))。

## solve

```cpp
template <class AL, class AR, class EL, class ER, class O>
void solve(const AL& add_left, const AR& add_right,
           const EL& erase_left, const ER& erase_right, const O& out);

template <class A, class E, class O>
void solve(const A& add, const E& erase, const O& out);
```

現在区間を [0, 0) から移動し、各クエリを処理します。

| コールバック | 動作 |
| --- | --- |
| add_left(i) | 左端に要素 i を追加 |
| add_right(i) | 右端に要素 i を追加 |
| erase_left(i) | 左端の要素 i を削除 |
| erase_right(i) | 右端の要素 i を削除 |
| out(idx) | 対応する区間に到達したときに呼ぶ |

各添字は0-indexedです。左右で共通の処理を使う場合は3引数版を指定できます。

**制約**：solve の呼び出し前に、外部の集計状態を空区間の状態に初期化すること。

**計算量**：端点の移動回数を D とすると O(Q + D)（各コールバックを定数時間とする）。

## 使用例

区間の和を入力順に求めます。

```cpp
Mo mo(queries, true);
long long sum = 0;
vector<long long> ans(queries.size());

mo.solve(
    [&](int i) { sum += A[i]; },
    [&](int i) { sum -= A[i]; },
    [&](size_t idx) { ans[idx] = sum; }
);
```

queries は0-indexedの半開区間の配列、A は元の配列です。
