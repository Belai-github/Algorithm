# 木全体の解析

[Graph](../Graph.md) · [共通仕様](../Graph.md#共通仕様)

以下のAPIは `Tree`、`WTree` など、`IsTree = true` の型でのみ利用できます。実際のグラフが有効な木であることが必要です。

## distance_from

```cpp
vector<D> T.distance_from(int s) const;
```

s から全頂点への単純路の重みの総和を返します。根付き木を作成して距離配列を取得する処理に相当します。負の重みも扱えます。

**制約**：s が有効な頂点番号。

**計算量**：O(N)。

## diameter

```cpp
graph::DiameterResult<D> T.diameter() const;

template<class D>
struct DiameterResult {
    D length;
    int u, v;
    vector<int> path, edge_ids;
};
```

2頂点間の単純路の重みの総和の最大値（木の直径）を求めます。

- `length`：直径の長さ。
- `u, v`：直径を達成する両端点。
- `path, edge_ids`：その経路の頂点列と辺ID列。

最大の経路が複数存在する場合はそのうち一つを返します。頂点が1個の場合や辺の重みがすべて0の場合は、両端点が同一になることがあります。

**制約**：全辺の重みが非負であること。負辺を含む場合は `std::domain_error` を送出します。

**計算量**：O(N)。

## centroids

```cpp
vector<int> T.centroids() const;
```

木の重心をすべて返します。重心とは、その頂点を削除したときに残る各連結成分の頂点数が N/2 以下となる頂点です。

**計算量**：O(N)。戻り値の要素数は1または2です。

## centroid_decomposition

```cpp
vector<int> T.centroid_decomposition() const;
```

木を重心で再帰的に分割し、重心木を構築します。戻り値 `p[v]` は重心木における頂点 v の親の頂点番号です。根の親は -1 です。

各段階の重心は、分割後の連結成分の頂点数に基づいて選びます。

**計算量**：O(N log N)。
