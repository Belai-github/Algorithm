# Aho_Corasick

複数のパターンをまとめて登録し、テキスト中での一致を列挙します。二つの型を選べます。

| 型 | 文字の範囲 |
| --- | --- |
| `Aho_Corasick` | `char` |
| `Aho_Corasick_26` | 英小文字（`'a'` ～ `'z'`） |

## インクルード

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Aho_Corasick.hpp"
```

C++20以降で使用します。

## 基本的な使い方

```cpp
Aho_Corasick_26 ac;
ac.add("he");
ac.add("she");
ac.build();
auto matches = ac.search("she");
```

## コンストラクタ / add / build

```cpp
Aho_Corasick();
Aho_Corasick(const vector<string>& patterns);
Aho_Corasick_26();
explicit Aho_Corasick_26(const vector<string>& patterns);

void add(const string& s);
void build();
```

| 構築式 | 初期状態 |
| --- | --- |
| `Aho_Corasick(patterns)`、`Aho_Corasick_26(patterns)` | 登録順にパターンを追加し、構築まで完了 |
| `Aho_Corasick_26()` | 空のトライ。add でパターンを登録し、最後に build を呼ぶ |
| `Aho_Corasick()` | 構築済みの空オートマトン |

**制約**

- add と build は構築前に使用します。build は1回呼びます。

- パターンは空でない文字列。
- 英小文字版で扱うパターン、テキスト、遷移の文字はすべて `'a'` ～ `'z'`。
- パターン数、状態数、文字列長は int の範囲内。

同じパターンを複数回登録した場合、一致時の ID は最後の登録に対応します。

**計算量**

トライの状態数を V、最大パターン長を L とします。

| API | 計算量 |
| --- | --- |
| add(s) | s の長さに比例 |
| build（Aho_Corasick） | 期待 O(V(1 + L)) |
| build（Aho_Corasick_26） | O(26V) |

パターン配列からの構築時間は、各パターンの登録時間と build の時間の和です。

## go / search

```cpp
int go(int v, char c) const;
vector<Match> search(const string& text) const;
template <class F> void search(const string& text, F&& on_match) const;

struct Match {
    int word_id, l, r;
};
```

### go

状態 v から文字 c を読んだときの遷移先の状態を返します。初期状態は 0 です。

**制約**：構築済みのオートマトンで、有効な状態 v と文字 c を指定すること。

**計算量**：Aho_Corasick は期待 O(L + 1)、Aho_Corasick_26 は O(1)。

### search

テキスト内のパターンの一致を列挙します。戻り値の各 Match はパターン ID（登録順、0-indexed）と一致箇所の半開区間 [l, r)（0-indexed）を持ちます。

一致の順序は右端の昇順、右端が同じ場合は長さの降順です。コールバック版は同じ順で `on_match(word_id, l, r)` を呼びます。

**制約**：構築済みのオートマトンで、型に対応する文字からなるテキストを指定すること。

**計算量**：テキスト長 N、一致数 K に対して O(N + K + 1)。Aho_Corasick では期待計算量です。コールバックの実行時間は加算します。

## 状態の参照

| メンバ | 内容 |
| --- | --- |
| `nodes`、`words`、`has_build` | 状態列、登録したパターン列、構築済みかどうか |
| `Node::idx` | 状態の添字 |
| `Node::fail` | トライに存在する最長の真の接尾辞に対応する状態 |
| `Node::out_link` | 失敗遷移でたどれる最も近い終端状態。存在しなければ 0 |
| `Node::end_idx` | この状態で終わるパターンの ID。終端でなければ `-1` |
| `Node::next` | `Aho_Corasick` ではトライに存在する辺。英小文字版では配列で、構築前の未定義の遷移は `-1`、構築後は全遷移を保持 |
| `Node::ch` | `Aho_Corasick` における親からの辺の文字。根では `'^'` |

英小文字版の `SIGMA` は 26 で、`to(char c)` は英小文字を 0 から 25 の添字に変換します。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Aho_Corasick.hpp"

int main() {
    Aho_Corasick_26 ac;
    ac.add("he");
    ac.add("she");
    ac.build();

    auto matches = ac.search("she");
    assert(matches.size() == 2);
    assert(matches[0].word_id == 1 && matches[0].l == 0 && matches[0].r == 3);
    assert(matches[1].word_id == 0 && matches[1].l == 1 && matches[1].r == 3);
}
```
