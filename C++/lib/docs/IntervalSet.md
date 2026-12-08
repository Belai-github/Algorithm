# IntervalSet

互いに重ならない半開区間 `[l, r)` を管理します。各区間には値が一つあり、同じ値を持つ区間が隣接すると一つの区間に結合します。保存区間に含まれる点を被覆済みと呼びます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "IntervalSet.hpp"
```

## API

```cpp
template <class T, class VAL = long long, bool InvertibleDel = true>
struct IntervalSet;
```

## コンストラクタ

```cpp
IntervalSet(const VAL& identity = VAL());
IntervalSet(const vector<VAL>& v, const VAL& identity = VAL());
```

第1の形式は空集合を作ります。第2の形式は配列の同値な連続部分をまとめ、`[0, v.size())` 全体を被覆します。たとえば `{1, 1, 2, 2, 3}` は値が順に 1、2、3 の区間 `[0, 2)`、`[2, 4)`、`[4, 5)` になります。

`identity` は未被覆の点を値で照会したときに返す値です。値が `identity` と等しい保存区間も被覆済みです。配列の長さは `int` と `T` で表現できる必要があります。

**計算量**　空集合は O(1)、配列からの構築は O(v.size())。保存区間数を `M` とすると使用領域は O(M) です。

## 検索と列挙

以下の `iterator` は `set<Node>::iterator` です。`Node` の公開メンバ `l`、`r`、`val` はそれぞれ左端、右端、値です。

| シグネチャ | 戻り値 |
| --- | --- |
| `iterator begin()`、`iterator end()` | 左端の昇順で列挙する範囲 |
| `iterator get(const T& p)` | `p` を含む区間。未被覆なら `end()` |
| `iterator lower_bound(const T& p)` | `p` を含む区間。未被覆なら `p` より右の最初の区間。該当区間がなければ `end()` |
| `VAL get_val(const T& p)`、`VAL operator[](const T& p)` | `p` の値。未被覆なら `identity` |
| `bool covered(const T& p)` | `p` が被覆済みか |
| `bool covered(const T& l, const T& r)` | `[l, r)` が単一の保存区間に含まれるか。`l == r` のときは常に `true` |
| `bool same(const T& p, const T& q)` | 両点が同じ保存区間に属するか。どちらかが未被覆なら `false` |
| `T get_mex(const T& p = 0)` | `p` が未被覆なら `p`。被覆済みならその保存区間の右端 |

`covered(l, r)` には `l <= r` が必要です。区間が複数にまたがる場合は、隙間なく被覆されていても `false` になります。`get_mex(p)` を `p` 以上で最小の未被覆整数を求める用途で使う場合は、隣接する被覆区間が一つに結合されていることが前提です。たとえば `insert` と `erase` で整数集合を管理する場合が該当します。

**計算量**　`begin()` と `end()` は O(1)、ほかは O(log(M + 2))。

`ostream` に `Node` を出力すると `([l, r): val)` 形式になります。`IntervalSet` を出力すると、保存区間を左端の昇順に列挙します。出力には端点と値のストリーム出力が必要で、時間は各区間の出力時間の総和に比例します。

## insert / erase / update

```cpp
void insert(const T& l, const T& r);
void erase(const T& l, const T& r);
void update(const T& l, const T& r, const VAL& val);
```

- `insert(l, r)` は `[l, r)` 全体に `VAL()` を代入します。
- `erase(l, r)` は `[l, r)` を未被覆にします。
- `update(l, r, val)` は `[l, r)` 全体に `val` を代入します。

**制約**　C++17 以降を使用します。更新区間は `0 <= l < r` を満たすように指定します。`T` は順序比較と `numeric_limits<T>::max()` が使える端点型、`VAL` はコピー、等値比較、デフォルト構築、整数 0 からの暗黙変換ができる型です。更新により削除されたノードのイテレータと参照は無効になります。保存済みノードの値を `update` に渡す場合は、先に値をコピーしてください。

**計算量**　更新前の保存区間数を `M`、処理する保存区間数を `k` として、償却 O(log(M + 2) + k)。コールバックの時間は別途加算します。

## コールバック

```cpp
template <class Add, class Del>
void insert(T l, T r, const Add& add, const Del& del);
template <class Add, class Del>
void erase(T l, T r, const Add& add, const Del& del);
template <class Add, class Del>
void update(T l, T r, const VAL& val, const Add& add, const Del& del);
```

各コールバックは `add(l, r, val)`、`del(l, r, val)` の形式で呼び出されます。コンストラクタとコールバックなしのオーバーロードでは通知しません。コールバックから同じ `IntervalSet` を変更すると走査中のイテレータが無効になることがあります。

- `InvertibleDel == true` のとき、保存区間を追加すると `add`、削除すると `del` を呼びます。区間を分割する際は元の区間全体に `del`、残す各区間に `add` を呼びます。区間集合に対応する集計値を保つには、`add` と `del` を互いに逆の操作にします。
- `InvertibleDel == false` のとき、`erase` は実際に削除する部分にだけ `del` を呼びます。たとえば削除した整数の個数や XOR の集計に使えます。`insert` と `update` では、同値の区間を結合する際に指定範囲の外側にも通知する場合があります。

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
