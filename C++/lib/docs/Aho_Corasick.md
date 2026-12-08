# Aho_Corasick

複数のパターンをまとめて登録し、テキスト中での一致を列挙します。`Aho_Corasick` は `char` をそのまま扱い、`Aho_Corasick_26` は英小文字用の遷移表を持ちます。どちらも C++20 以降で使用します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Aho_Corasick.hpp"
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

パターン配列を渡すと、配列の順に登録して `build()` まで行います。順に追加する場合は、`Aho_Corasick_26()` で空のトライを作り、`add(s)` で登録を済ませてから `build()` を 1 回呼びます。`Aho_Corasick()` は構築済みの空オートマトンを作ります。`add()` と `build()` を呼べるのは構築前だけです。

パターンには空でない文字列を指定します。同じ文字列を複数回登録すると、一致時には最後に登録した ID が返ります。`Aho_Corasick_26` ではパターン、テキスト、遷移に渡す文字をすべて `'a'` から `'z'` の範囲に収めます。パターン数、状態数、文字列長は `int` の範囲に収めます。

`add(s)` は `s` の長さに比例します。`build()` はトライの状態数を `V`、最大パターン長を `L` とすると、`Aho_Corasick` で期待 O(V(1 + L))、`Aho_Corasick_26` で O(26V) です。前者の上界は各辺から失敗遷移をたどる回数を数えたものです。パターン配列からの構築には登録時間もかかります。

## go / search

```cpp
int go(int v, char c) const;
vector<Match> search(const string& text) const;
template <class F> void search(const string& text, F&& on_match) const;

struct Match {
    int word_id, l, r;
};
```

いずれも構築済みのオートマトンで呼びます。`go(v, c)` は有効な状態 `v` から文字 `c` を読んだときの遷移先を返します。初期状態は 0 です。計算量は `Aho_Corasick` で期待 O(L + 1)、`Aho_Corasick_26` で O(1) です。

`search(text)` は初期状態からテキストを走査します。各一致について、登録順の 0 始まりのパターン ID と、0 始まりの半開区間 `[l, r)` を返します。一致は右端の昇順、右端が同じなら長さの降順です。コールバック版は同じ順で `on_match(word_id, l, r)` を呼びます。

テキスト長を `N`、一致の数を `K` とすると、計算量は O(N + K + 1) です。ハッシュ表を使う `Aho_Corasick` では期待計算量です。コールバックにかかる時間は別途加算します。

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
