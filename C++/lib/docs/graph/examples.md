# 使用例

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

各例は必要な頂点数・辺数・頂点の値などを入力済みとし、`using namespace std;` を用います。

## 最短経路数を求める

重みがすべて正の有向グラフに対して、始点 s から各頂点への最短経路数を数えます。

```cpp
WDiGraph G(N, M);
cin >> G;

const long long MOD = 998244353;
vector<long long> cnt(N);
cnt[s] = 1;

auto d = G.dijkstra(s,
    graph::on_relax([&](const auto& e, auto old, auto next) {
        cnt[e.to] = cnt[e.from];
    }),
    graph::on_tie([&](const auto& e, auto dist) {
        cnt[e.to] = (cnt[e.to] + cnt[e.from]) % MOD;
    })
);
```

重みが正なら、最短路上で距離が厳密に増加するため、Dijkstra法の距離確定順に経路数を集約できます。重み0の辺がある場合は、同距離の頂点間の依存関係に対処する必要があります。

## 一部の辺を除外して探索する

辺IDを利用すれば、グラフを作り直さずに探索対象を変更できます。

```cpp
vector<bool> blocked(G.m(), false);
blocked[removed_edge_id] = true;

auto d = G.bfs(s,
    graph::allow_edge([&](const auto& e) {
        return !blocked[e.id];
    })
);
```

## 部分木DPと全方位木DPの切り替え

木の各頂点が重み A[v] を持つとします。次の遷移は、ボトムアップDPでも全方位木DPでも共通して使用できます。

```cpp
Tree T(N);
cin >> T;
auto R = T.rooted(0);

auto op = [](long long a, long long b) { return a + b; };
auto put_edge = [](long long x, const auto&) { return x; };
auto put_vertex = [&](long long x, int v) { return x + A[v]; };

auto sub = R.bottom_up_dp(op, 0LL, put_edge, put_vertex);
auto all = R.rerooting_dp(op, 0LL, put_edge, put_vertex);
```

`sub[v]` は根0の部分木の頂点重みの総和、`all[v]` は木全体の頂点重みの総和です。根によって結果が変わる例は [rerooting_dp](tree_dp.md#rerooting_dp) を参照してください。

## HLDとACLのsegtreeによる経路和

頂点の値をHLD順に並べ替え、経路を区間に分解します。この例のみACLの `<atcoder/segtree>` が必要です。

```cpp
#include <atcoder/segtree>
long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }
```

```cpp
auto R = T.rooted(0);
vector<long long> values(N);
for (int v = 0; v < N; ++v) values[R.in(v)] = A[v];

atcoder::segtree<long long, op, e> seg(values);

// 頂点 v の値を x に変更
seg.set(R.in(v), x);

// u-v 間の経路和
long long ans = 0;
R.for_each_path(u, v, [&](int l, int r) {
    ans += seg.prod(l, r);
});

// 頂点 v の部分木の和
auto [l, r] = R.subtree_interval(v);
long long subtree_sum = seg.prod(l, r);
```

経路和は O(log² N)、点更新と部分木和は O(log N) です。和は可換なので区間の方向を無視できます。行列積などの非可換演算の場合は、逆順に集約するデータ構造も用意し、3引数コールバックで `rev` を参照します。
