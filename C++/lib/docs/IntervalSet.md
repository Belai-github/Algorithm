# IntervalSet

互いに重ならない半開区間と、各区間に対応する値を管理します。区間の代入、削除、点の値の取得に使います。

## インクルード

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "IntervalSet.hpp"
```

C++17以降で使用します。

## 基本的な使い方

```cpp
IntervalSet<int> s(-1);
s.update(0, 5, 2); // [0, 5) に 2 を代入
s.erase(1, 3);     // [1, 3) を未被覆にする
// 保存区間: [0, 1): 2, [3, 5): 2
assert(s[2] == -1);
assert(s[4] == 2);
```

## 共通仕様

```cpp
template <class T, class VAL = long long, bool InvertibleDel = true>
struct IntervalSet;
```

| 型・引数 | 意味 |
| --- | --- |
| `T` | 区間の端点の型 |
| `VAL` | 区間の値の型 |
| `InvertibleDel` | [コールバックの通知方式](#コールバック) |

区間は半開区間 `[l, r)` です。隣接する同じ値の区間は一つに結合します。保存区間に含まれる点を被覆済みと呼び、未被覆の点の値は `identity` とします。被覆状態と値は独立なので、`identity` と等しい値の区間も保存できます。

### Node

```cpp
struct Node {
    T l, r;
    VAL val;
};
```

`l` は左端、`r` は右端、`val` は値です。`iterator` は `set<Node>::iterator` を表します。

**型の制約**

- T：順序比較と `numeric_limits<T>::max()` を利用可能。
- VAL：コピー、等値比較、デフォルト構築、整数 0 からの暗黙変換が可能。

以下、M は保存区間数です。

## コンストラクタ

```cpp
IntervalSet(const VAL& identity = VAL());
IntervalSet(const vector<VAL>& v, const VAL& identity = VAL());
```

| 引数 | 初期状態 |
| --- | --- |
| identity のみ | 空集合 |
| v、identity | 配列 v の同値な連続部分を区間にまとめる |

例えば `{1, 1, 2, 2, 3}` から構築すると、`[0, 2): 1`、`[2, 4): 2`、`[4, 5): 3` となります。

**制約**：配列の長さは int と T で表現可能。

**計算量**：空集合は O(1)、配列からの構築は O(v.size())。使用領域は O(M)。

## 値と区間の検索

| API | 戻り値 |
| --- | --- |
| `begin()`、`end()` | 左端の昇順で列挙するイテレータ範囲 |
| `get(p)` | p を含む区間のイテレータ。未被覆なら end() |
| `lower_bound(p)` | p を含む区間、または p より右の最初の区間のイテレータ。該当なしなら end() |
| `get_val(p)`、`operator[](p)` | p の値。未被覆なら identity |
| `covered(p)` | p が被覆済みか |
| `same(p, q)` | p、q が同じ保存区間に属するか。どちらかが未被覆なら false |

```cpp
iterator begin();
iterator end();
iterator get(const T& p);
iterator lower_bound(const T& p);
VAL get_val(const T& p);
VAL operator[](const T& p);
bool covered(const T& p);
bool same(const T& p, const T& q);
```

**計算量**：begin、end は O(1)、その他は O(log(M + 2))。

## covered（区間）

```cpp
bool covered(const T& l, const T& r);
```

半開区間 `[l, r)` 全体を含む一つの保存区間が存在すれば真を返します。空区間では常に真です。

例えば `[0, 2): 1`、`[2, 4): 2` を保存している場合、`covered(0, 4)` は偽、`covered(0, 2)` は真です。

**制約**：l は r 以下。

**計算量**：O(log(M + 2))。

## get_mex

```cpp
T get_mex(const T& p = 0);
```

| p の状態 | 戻り値 |
| --- | --- |
| 未被覆 | p |
| 被覆済み | p を含む保存区間の右端 |

p 以上で最小の未被覆整数（mex）を求める用途では、隣接する被覆区間が結合されていることが必要です。例えば `insert` と `erase` で管理する整数集合がこの条件を満たします。

**計算量**：O(log(M + 2))。

## insert / erase / update

```cpp
void insert(const T& l, const T& r);
void erase(const T& l, const T& r);
void update(const T& l, const T& r, const VAL& val);
```

| API | 操作 |
| --- | --- |
| insert(l, r) | [l, r) に VAL() を代入 |
| erase(l, r) | [l, r) を未被覆にする |
| update(l, r, val) | [l, r) に val を代入 |

**制約**

- 更新区間は 0 以上の左端 l と、l より大きい右端 r を持つこと。
- 保存済みノードの値を update に渡す場合は、先に値をコピーすること。

更新によって削除されたノードのイテレータと参照は無効になります。

**計算量**：更新前の保存区間数を M、処理する保存区間数を k として、償却 O(log(M + 2) + k)。コールバックの時間は別途加算します。

## コールバック

```cpp
template <class Add, class Del>
void insert(T l, T r, const Add& add, const Del& del);
template <class Add, class Del>
void erase(T l, T r, const Add& add, const Del& del);
template <class Add, class Del>
void update(T l, T r, const VAL& val, const Add& add, const Del& del);
```

区間を追加・削除するときに、`add(l, r, val)`、`del(l, r, val)` を呼び出します。通知範囲はテンプレート引数 InvertibleDel で選択します。

### InvertibleDel = true（既定）

保存区間の追加・削除を通知します。

例えば `[0, 5): 2` から `[1, 3)` を削除すると、元の区間全体を削除する通知と、残す区間 `[0, 1): 2`、`[3, 5): 2` を追加する通知が発生します。通知の列挙は発生順を表すものではありません。

区間集合に対応する集計値を保つには、add と del を互いに逆の操作にします。

### InvertibleDel = false

`erase` では実際に削除する部分だけを del に渡します。例えば上記の削除では `del(1, 3, 2)` が呼ばれます。削除した整数の個数や XOR の集計に使えます。

`insert` と `update` では同値の区間の結合時に指定範囲の外側も通知対象となる場合があります。

**共通の制約**

- 通知はコールバック付きの更新オーバーロードで発生します。コンストラクタと通常の更新オーバーロードでは発生しません。
- コールバック中に同じ IntervalSet を変更しないこと（走査中のイテレータが無効になる可能性があるため）。

## ストリーム出力

Node は `([l, r): val)` 形式で出力されます。IntervalSet は保存区間を左端の昇順に列挙します。

**制約**：端点と値がストリーム出力可能。

**計算量**：各区間の出力時間の総和。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "IntervalSet.hpp"

int main() {
    long long sum = 0;
    auto add = [&](int l, int r, long long val) { sum += (r - l) * val; };
    auto del = [&](int l, int r, long long val) { sum -= (r - l) * val; };

    IntervalSet<int> s(-1);
    s.update(0, 5, 2, add, del);
    s.erase(1, 3, add, del);
    assert(sum == 6);
    assert(!s.covered(1));
    assert(s[1] == -1);
    assert(s.get_mex() == 1);
}
```

区間の値の総和を保つ使用例は [yukicoder No.3017 交互浴](https://yukicoder.me/problems/no/3017)、削除した部分の XOR を求める使用例は [CPSCO 2019 Session 1 E - Exclusive OR Queries](https://atcoder.jp/contests/cpsco2019-s1/tasks/cpsco2019_s1_e) を参照してください。

実装の参考資料は [区間集合](https://github.com/drken1215/algorithm/blob/master/tests/OtherAlgorithmExamples/DataStructure/intervals_set.cpp) と [削除部分を通知する区間集合](https://github.com/drken1215/algorithm/blob/master/tests/OtherAlgorithmExamples/DataStructure/intervals_set_with_noninvertible_del.cpp) です。
