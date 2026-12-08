# Euler Tour・HLD・補助木

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

重い子（部分木サイズが最大の子）を優先してDFSし、各頂点を訪問順に並べます。この頂点列をHLD順のEuler Tourと呼びます。各頂点は1回ずつ現れ、部分木は連続区間になります。同じ部分木サイズの子が複数あれば、隣接リストで先に現れる子を重い子とします。

[rooted()](rooted_tree.md#rooted) の構築時に O(N) で前計算します。

## in / out / vertex_at / subtree_interval

```cpp
int in(int v) const;
int out(int v) const;
int vertex_at(int i) const;
pair<int, int> subtree_interval(int v) const;
```

| API | 戻り値 |
| --- | --- |
| `in(v)` | 頂点 v のEuler Tour上の位置 |
| `out(v)` | v の部分木区間の右端（含まない） |
| `vertex_at(i)` | 位置 i の元の頂点番号 |
| `subtree_interval(v)` | `[in(v), out(v))` の両端の組 |

**計算量**：各 O(1)。

例えば次の木を頂点0で根付けるとします。

```text
    0
   / \
  1   2
 / \
3   4
```

辺を (0,1)、(0,2)、(1,3)、(1,4) の順に登録した場合、HLD順は `[0, 1, 3, 4, 2]` です。

| 頂点 v | in(v) | out(v) | 対応する部分木区間 |
| ------ | ----: | -----: | ------------------ |
| 0      |     0 |      5 | [0,5)              |
| 1      |     1 |      4 | [1,4)              |
| 2      |     4 |      5 | [4,5)              |
| 3      |     2 |      3 | [2,3)              |
| 4      |     3 |      4 | [3,4)              |

## path_segments

```cpp
vector<graph::PathSegment> path_segments(
    int u, int v, bool edge_mode = false
) const;

struct PathSegment {
    int l, r;
    bool rev;
};
```

u–v 間の経路をHLD順の半開区間に分解し、u から v へ進む順序で返します。

`rev = false` は区間内を l から r−1 の順に、`rev = true` は r−1 から l の順に処理することを表します。非可換な演算を用いる場合はこの向きを考慮してください。

- `edge_mode = false`：経路上の頂点をすべて含みます。
- `edge_mode = true`：各辺をその子頂点の配列位置で表し、LCAの位置を除外します。u=v の場合は空配列を返します。

**計算量**：O(log N)。返される区間数も O(log N) です。

## for_each_path / for_each_subtree

```cpp
template<class F>
void for_each_path(int u, int v, F&& f, bool edge_mode = false) const;
template<class F>
void for_each_subtree(int v, F&& f, bool edge_mode = false) const;
```

`for_each_path` は `path_segments` の各区間について f を実行します。f は次のいずれかの形式です。

```cpp
void f(int l, int r);
void f(int l, int r, bool rev);
```

両方の形式で呼び出せる場合は3引数形式を使用します。

`for_each_subtree` は部分木区間に対して `f(l, r)` を1回実行します。`edge_mode = true` なら部分木の根に対応する位置を除きます。空区間では実行しません。

**計算量**：コールバックを除いて経路は O(log N)、部分木は O(1)。

**使用例**

```cpp
R.for_each_path(u, v, [&](int l, int r) {
    seg.apply(l, r, x);
});
R.for_each_subtree(v, [&](int l, int r) {
    ans = seg.prod(l, r);
});
```

[ACLのsegtreeを用いた経路和の例](examples.md#hldとaclのsegtreeによる経路和)も参照してください。

## virtual_tree

```cpp
graph::VirtualTreeResult<D> virtual_tree(vector<int> vs) const;

template<class D>
struct VirtualTreeResult {
    struct Edge {
        int from, to;
        D cost;
    };
    vector<int> vertices;
    vector<Edge> edges;
};
```

指定頂点集合と必要なLCAだけを残した補助木（Virtual Tree）を構築します。指定頂点間の経路に含まれる分岐点を残し、それ以外の経路を1本の辺にまとめます。

`vertices` は補助木の頂点の元の番号で、HLD順に並びます。空でなければ先頭が補助木の根です。各辺は親から子への向きで、`cost` は元の木上の経路の重みの総和です。

**制約**：vs の各頂点番号が有効であること。重複や空集合を許します。

**計算量**：O(K log(K+2)+K log N)。K は入力頂点数。重複除去後の指定頂点数が k なら、k が1以上の場合の補助木の頂点数は高々 2k−1 です。
