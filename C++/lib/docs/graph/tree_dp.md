# 木DP

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

木DPの探索順はライブラリが管理し、利用者は状態の型と遷移を定義します。

| 解きたい問題                       | API                                           |
| ---------------------------------- | --------------------------------------------- |
| 各部分木の結果を共通演算で集約する | `R.bottom_up_dp(op, e, put_edge, put_vertex)` |
| 子の処理順や遷移全体を自分で決める | `R.bottom_up_dp<T>(transition)`               |
| 親から子に状態を伝える             | `R.top_down_dp(root_value, transition)`       |
| 全頂点を根とした結果を求める       | `R.rerooting_dp(op, e, put_edge, put_vertex)` |

## 共通の状態と演算

4引数のボトムアップDPと全方位木DPは共通の遷移形式を使います。

- `S`：隣接部分木の情報を集約する型。
- `V`：頂点のDP値の型。

`S` と `V` は独立に指定できます。

```cpp
S op(S a, S b);
S e;                              // 単位元の値
S put_edge(V x, const Edge& edge);
V put_vertex(S x, int v);
```

| 引数         | 意味                                                       |
| ------------ | ---------------------------------------------------------- |
| `op`         | 複数の隣接部分木から得た集約状態を結合する                 |
| `e`          | 空の集約状態を表す単位元の値             |
| `put_edge`   | 辺を渡った先で集約する値を、移動元のDP値から求める |
| `put_vertex` | 集約済みの状態に頂点自身の情報を反映して頂点のDP値を作る   |

引数は関数オブジェクトとして渡します。上記の値渡しのシグネチャは概念的なもので、呼び出しに適合する `const&` なども使用できます。S は `e` のコピーや結果の代入に対応する必要があります。V は結果として保持でき、必要な呼び出しと移動に対応する型にしてください。

ある頂点 v の子 c からDP値を受け取る場合、計算は次のようになります。

```text
dp[c] ── put_edge(dp[c], c → v) ──┐
dp[d] ── put_edge(dp[d], d → v) ──┼── op で集約 ── put_vertex(x, v) ── dp[v]
dp[f] ── put_edge(dp[f], f → v) ──┘
                                 e から開始
```

`put_edge` の辺の向きはDPを伝播する方向です。ボトムアップでは子 → 親、全方位木DPの親側からの伝播では親 → 子になります。保存時の向きと異なる場合でも `id` は同じです。

葉のDP値は `put_vertex(e, v)` です。

## bottom_up_dp（4引数）

```cpp
template<class Op, class S, class PutEdge, class PutVertex>
vector<V> bottom_up_dp(Op op, S e, PutEdge put_edge, PutVertex put_vertex) const;
```

根付き木の各頂点について、その部分木に対するDP値を求めます。

頂点 v を帰りがけ順に処理します。各子 c の計算済みDP値に `put_edge` を適用し、元の隣接リスト順に `op` で集約します。最後に `put_vertex` を適用して v のDP値を確定させます。

**制約**

- 各関数が上記の状態型に適合すること。
- モノイドとして使用する場合、`op` は結合的で、e はその単位元であること。固定順の左畳み込みとしてのみ使う場合は、結合則を持たない演算も記述できます。
- 全方位木DPと遷移定義を共有する場合は、[rerooting_dp の制約](#rerooting_dp)も満たすこと。

**計算量**：O(N)。状態のコピーや各演算の計算量を含める場合はその分を加算します。

**使用例：部分木の頂点重みの総和**

```cpp
auto op = [](long long a, long long b) { return a + b; };
auto put_edge = [](long long x, const auto&) { return x; };
auto put_vertex = [&](long long x, int v) { return x + A[v]; };

auto dp = R.bottom_up_dp(op, 0LL, put_edge, put_vertex);
// dp[v] = 頂点 v の部分木の A の総和
```

## bottom_up_dp（1引数）

```cpp
template<class T, class F>
vector<T> bottom_up_dp(F&& transition) const;
```

各頂点のDP値を、子の計算済みDP値全体から任意の関数で求めます。DP型 T は明示的に指定します。

```cpp
// R の内部に定義されている型
template<class T>
struct ChildDP {
    const Edge& edge;
    const T& value;
};

// transition の概念的なシグネチャ
T transition(int v, const vector<ChildDP<T>>& children);
```

| `children` の要素 | 内容 |
| --- | --- |
| `edge` | 親 v から子への辺 |
| `value` | 子の計算済みDP値への参照 |

`children` は元の隣接リスト順に並び、葉では空です。`transition` の中で子の処理順を選べるため、例えば子の状態サイズ順に処理できます。

**制約**

- `transition` は頂点 v と子の情報を受け取り、T に構築可能な値を返すこと。
- 子の情報は読み取り専用です。子のDP値を破壊的に変更しないこと。
- `children` とその参照はコールバックの呼び出し中だけ利用すること。
- 結合則・単位元は要求しません。

**計算量**：O(N) の探索・子の参照列の構築に、各頂点の `transition` の計算時間と結果の構築・移動の時間を加えたものです。

**使用例：子のDPを逆順に処理する**

```cpp
auto dp = R.bottom_up_dp<long long>(
    [&](int v, const auto& children) {
        long long x = A[v];
        for (auto it = children.rbegin(); it != children.rend(); ++it) {
            x += it->value;
        }
        return x;
    }
);
```

**使用例：子の状態サイズ順に処理する**

```cpp
auto dp = R.bottom_up_dp<vector<long long>>(
    [&](int v, const auto& children) {
        vector<int> order(children.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) {
            return children[i].value.size() < children[j].value.size();
        });

        vector<long long> res{0, A[v]};
        for (int i : order) {
            const auto& child = children[i].value;
            // 頂点をちょうど k 個選ぶ最大重み：max-plus 畳み込み
            vector<long long> next(res.size() + child.size() - 1,
                                   numeric_limits<long long>::lowest());
            for (size_t a = 0; a < res.size(); ++a) {
                for (size_t b = 0; b < child.size(); ++b) {
                    next[a+b] = max(next[a+b], res[a] + child[b]);
                }
            }
            res = move(next);
        }
        return res;
    }
);
// dp[v][k] = v の部分木からちょうど k 頂点選ぶ最大重み
```

この例では任意の頂点集合を選ぶため、DP配列に含まれる個数はすべて実現可能です。選択に制約を追加する場合は、到達不能状態の処理と加算時のオーバーフロー対策が必要になります。

## top_down_dp

```cpp
template<class T, class F>
vector<T> top_down_dp(T root_value, F&& transition) const;
```

根のDP値を `root_value` とし、親から子へ行きがけ順に状態を伝播します。

```cpp
T transition(const T& parent_value, const Edge& edge);
```

辺の向きは親 → 子です。根については `transition` を呼びません。

**計算量**：O(N)。遷移や状態の構築・移動の時間が定数でない場合は加算します。

**使用例：根からの距離**

```cpp
auto dp = R.top_down_dp(0LL, [](long long x, const auto& e) {
    return x + e.cost;
});
```

## rerooting_dp

```cpp
// 根付き木 R のメンバ
template<class Op, class S, class PutEdge, class PutVertex>
vector<V> rerooting_dp(Op op, S e, PutEdge put_edge, PutVertex put_vertex) const;

// 木 T のメンバ
template<class... A>
auto rerooting_dp(A&&... args) const;
```

各頂点 v について、木全体を v で根付けた場合の根のDP値 `ans[v]` を返します。同じ遷移を使った `T.rooted(v).bottom_up_dp(op, e, put_edge, put_vertex)[v]` と一致します。

T に対する呼び出しは `T.rooted(0).rerooting_dp(...)` に相当します。R に対する呼び出しでは前計算済みの根付き木を利用します。

**制約**

- 集約演算 `op` は結合則を満たすこと。
- e は左右の単位元であること。
- `put_edge`、`put_vertex` は与えられた状態と辺・頂点に基づいて結果を定義し、同じ入力には同じ値を返すこと。
- 集約状態 S はコピー・代入可能であり、頂点状態 V は結果として保持できること。
- `op` の可換性は不要です。元の隣接リスト順を維持します。

**計算量**：時間・空間ともに O(N)。各演算・状態コピーのコストが定数である場合の計算量です。

**使用例：各頂点から最遠の頂点までの距離**

全辺の重みが非負で、頂点自身も候補に含める場合です。

```cpp
auto op = [](long long a, long long b) { return max(a, b); };
auto put_edge = [](long long x, const auto& e) {
    return x + e.cost;
};
auto put_vertex = [](long long x, int) { return x; };

auto ans = T.rerooting_dp(op, 0LL, put_edge, put_vertex);
```

**使用例：各頂点から全頂点への距離の総和**

集約状態に距離の総和と頂点数を持たせます。ある隣接部分木から辺を1本渡ると、その部分木のすべての頂点への距離に辺の重みが加算されます。

```cpp
struct S {
    long long sum;
    long long size;
};

auto op = [](S a, S b) -> S {
    return {a.sum + b.sum, a.size + b.size};
};

auto put_edge = [](S x, const auto& e) -> S {
    return {x.sum + x.size * e.cost, x.size};
};

auto put_vertex = [](S x, int v) -> S {
    return {x.sum, x.size + 1};
};

auto ans = T.rerooting_dp(op, S{0, 0}, put_edge, put_vertex);
// ans[v].sum = v から全頂点への距離の総和
```
