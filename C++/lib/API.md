# API索引

関数名・型名・マクロ名から該当する仕様へ移動できます。関連する操作は同じ節にまとめています。[ライブラリ一覧](README.md)

## グラフ・木

### Graph

[概要](docs/Graph.md)

**構築・辺の操作**：[`BasicGraph`](docs/graph/construction.md#コンストラクタ)、[`Graph`](docs/graph/construction.md#コンストラクタ)、[`DiGraph`](docs/graph/construction.md#コンストラクタ)、[`WGraph`](docs/graph/construction.md#コンストラクタ)、[`WDiGraph`](docs/graph/construction.md#コンストラクタ)、[`Tree`](docs/graph/construction.md#コンストラクタ)、[`WTree`](docs/graph/construction.md#コンストラクタ)、[`operator>>`](docs/graph/construction.md#operator)、[`zero_based`](docs/graph/construction.md#operator)、[`add_edge`](docs/graph/construction.md#add_edge)、[`Edge`](docs/graph/construction.md#辺と隣接リストの参照)、[`n`](docs/graph/construction.md#辺と隣接リストの参照)、[`m`](docs/graph/construction.md#辺と隣接リストの参照)、[`edges`](docs/graph/construction.md#辺と隣接リストの参照)、[`edge`](docs/graph/construction.md#辺と隣接リストの参照)、[`operator[]`](docs/graph/construction.md#辺と隣接リストの参照)、[`degree`](docs/graph/construction.md#辺と隣接リストの参照)

**最短路**：[`bfs`](docs/graph/shortest_path.md#bfs)、[`zero_one_bfs`](docs/graph/shortest_path.md#zero_one_bfs)、[`dijkstra`](docs/graph/shortest_path.md#dijkstra)、[`bellman_ford`](docs/graph/shortest_path.md#bellman_ford)、[`floyd_warshall`](docs/graph/shortest_path.md#floyd_warshall)、[`dag_shortest_path`](docs/graph/shortest_path.md#dag_shortest_path)

**探索結果型**：[`ShortestPathResult`](docs/graph/search_result.md#shortestpathresult)、[`reachable`](docs/graph/search_result.md#shortestpathresult)、[`dist`](docs/graph/search_result.md#shortestpathresult)、[`parent`](docs/graph/search_result.md#shortestpathresult)、[`parent_edge`](docs/graph/search_result.md#shortestpathresult)、[`settled`](docs/graph/search_result.md#shortestpathresult)、[`complete`](docs/graph/search_result.md#shortestpathresult)、[`inf`](docs/graph/search_result.md#shortestpathresult)、[`path`](docs/graph/search_result.md#経路復元)、[`edge_path`](docs/graph/search_result.md#経路復元)、[`complete（早期終了）`](docs/graph/search_result.md#早期終了)、[`BellmanFordResult`](docs/graph/search_result.md#bellmanfordresult)、[`finite`](docs/graph/search_result.md#bellmanfordresult)、[`negative`](docs/graph/search_result.md#bellmanfordresult)、[`has_negative_cycle`](docs/graph/search_result.md#bellmanfordresult)

**探索・コールバック**：[`dfs`](docs/graph/traversal.md#dfs--dfs_all)、[`dfs_all`](docs/graph/traversal.md#dfs--dfs_all)、[`DFSResult`](docs/graph/traversal.md#dfs--dfs_all)、[`on_discover`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`on_settle`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`on_edge`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`on_relax`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`on_tie`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`on_finish`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`allow_edge`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`edge_cost`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`stop`](docs/graph/traversal.md#bfs0-1-bfsdijkstra法のイベント)、[`on_enter`](docs/graph/traversal.md#dfsのコールバック)、[`on_exit`](docs/graph/traversal.md#dfsのコールバック)、[`on_tree_edge`](docs/graph/traversal.md#dfsのコールバック)、[`on_back_edge`](docs/graph/traversal.md#dfsのコールバック)、[`on_return`](docs/graph/traversal.md#dfsのコールバック)

**グラフの解析・変換**：[`connected_components`](docs/graph/analysis.md#connected_components)、[`is_tree`](docs/graph/analysis.md#is_tree--validate_tree)、[`validate_tree`](docs/graph/analysis.md#is_tree--validate_tree)、[`is_bipartite`](docs/graph/analysis.md#is_bipartite)、[`find_cycle`](docs/graph/analysis.md#find_cycle)、[`scc`](docs/graph/analysis.md#scc)、[`condensation`](docs/graph/analysis.md#condensation)、[`topological_sort`](docs/graph/analysis.md#topological_sort)、[`lowlink`](docs/graph/analysis.md#lowlink)、[`biconnected_components`](docs/graph/analysis.md#biconnected_components)、[`two_edge_connected_components`](docs/graph/analysis.md#two_edge_connected_components)、[`kruskal`](docs/graph/analysis.md#kruskal)、[`eulerian_trail`](docs/graph/analysis.md#eulerian_trail)、[`reversed`](docs/graph/analysis.md#reversed)、[`SCCResult`](docs/graph/analysis.md#scc)、[`LowLinkResult`](docs/graph/analysis.md#lowlink)、[`BiconnectedResult`](docs/graph/analysis.md#biconnected_components)、[`TrailResult`](docs/graph/analysis.md#eulerian_trail)、[`MSTResult`](docs/graph/analysis.md#kruskal)

**根付き木**：[`rooted`](docs/graph/rooted_tree.md#rooted)、[`RootedTree`](docs/graph/rooted_tree.md#rooted)、[`root`](docs/graph/rooted_tree.md#基本情報)、[`graph`](docs/graph/rooted_tree.md#基本情報)、[`parent`](docs/graph/rooted_tree.md#基本情報)、[`parent_edge`](docs/graph/rooted_tree.md#基本情報)、[`depth`](docs/graph/rooted_tree.md#基本情報)、[`dist_from_root`](docs/graph/rooted_tree.md#基本情報)、[`subtree_size`](docs/graph/rooted_tree.md#基本情報)、[`children`](docs/graph/rooted_tree.md#基本情報)、[`parents`](docs/graph/rooted_tree.md#基本情報)、[`parent_edges`](docs/graph/rooted_tree.md#基本情報)、[`depths`](docs/graph/rooted_tree.md#基本情報)、[`distances_from_root`](docs/graph/rooted_tree.md#基本情報)、[`subtree_sizes`](docs/graph/rooted_tree.md#基本情報)、[`preorder`](docs/graph/rooted_tree.md#基本情報)、[`postorder`](docs/graph/rooted_tree.md#基本情報)、[`euler_order`](docs/graph/rooted_tree.md#基本情報)、[`lca`](docs/graph/rooted_tree.md#lca--dist--edge_distance--is_ancestor--on_path)、[`dist`](docs/graph/rooted_tree.md#lca--dist--edge_distance--is_ancestor--on_path)、[`edge_distance`](docs/graph/rooted_tree.md#lca--dist--edge_distance--is_ancestor--on_path)、[`is_ancestor`](docs/graph/rooted_tree.md#lca--dist--edge_distance--is_ancestor--on_path)、[`on_path`](docs/graph/rooted_tree.md#lca--dist--edge_distance--is_ancestor--on_path)、[`kth_ancestor`](docs/graph/rooted_tree.md#kth_ancestor--jump)、[`jump`](docs/graph/rooted_tree.md#kth_ancestor--jump)、[`path`](docs/graph/rooted_tree.md#path--edge_path)、[`edge_path`](docs/graph/rooted_tree.md#path--edge_path)

**Euler Tour・HLD・補助木**：[`in`](docs/graph/hld.md#in--out--vertex_at--subtree_interval)、[`out`](docs/graph/hld.md#in--out--vertex_at--subtree_interval)、[`vertex_at`](docs/graph/hld.md#in--out--vertex_at--subtree_interval)、[`subtree_interval`](docs/graph/hld.md#in--out--vertex_at--subtree_interval)、[`path_segments`](docs/graph/hld.md#path_segments)、[`PathSegment`](docs/graph/hld.md#path_segments)、[`for_each_path`](docs/graph/hld.md#for_each_path--for_each_subtree)、[`for_each_subtree`](docs/graph/hld.md#for_each_path--for_each_subtree)、[`virtual_tree`](docs/graph/hld.md#virtual_tree)、[`VirtualTreeResult`](docs/graph/hld.md#virtual_tree)

**木全体の解析**：[`distance_from`](docs/graph/tree_analysis.md#distance_from)、[`diameter`](docs/graph/tree_analysis.md#diameter)、[`centroids`](docs/graph/tree_analysis.md#centroids)、[`centroid_decomposition`](docs/graph/tree_analysis.md#centroid_decomposition)、[`DiameterResult`](docs/graph/tree_analysis.md#diameter)

**木DP**：[`bottom_up_dp（4引数）`](docs/graph/tree_dp.md#bottom_up_dp4引数)、[`bottom_up_dp（1引数）`](docs/graph/tree_dp.md#bottom_up_dp1引数)、[`ChildDP`](docs/graph/tree_dp.md#bottom_up_dp1引数)、[`top_down_dp`](docs/graph/tree_dp.md#top_down_dp)、[`rerooting_dp`](docs/graph/tree_dp.md#rerooting_dp)


### ImplicitDijkstra

[概要](docs/ImplicitDijkstra.md)

[`ImplicitDijkstraSequence`](docs/ImplicitDijkstra.md#implicitdijkstrasequence)、[`UNIQUE_PATH`](docs/ImplicitDijkstra.md#unique_path)

### exdsu

[概要](docs/exdsu.md)

[`exdsu`](docs/exdsu.md#コンストラクタ)、[`leader`](docs/exdsu.md#連結成分の操作)、[`same`](docs/exdsu.md#連結成分の操作)、[`size`](docs/exdsu.md#連結成分の操作)、[`merge`](docs/exdsu.md#連結成分の操作)、[`groups`](docs/exdsu.md#連結成分の操作)、[`get`](docs/exdsu.md#get--apply)、[`apply`](docs/exdsu.md#get--apply)、[`atcoder::potential`](docs/exdsu.md#potential演算の指定)、[`potential`](docs/exdsu.md#potential--diff)、[`diff`](docs/exdsu.md#potential--diff)、[`merge（ポテンシャル差）`](docs/exdsu.md#mergeポテンシャル差の指定)

## データ構造・区間クエリ

### CumSum2D

[概要](docs/CumSum2D.md)

[`CumSum2D`](docs/CumSum2D.md#コンストラクタ)、[`s`](docs/CumSum2D.md#コンストラクタ)、[`query`](docs/CumSum2D.md#query)

### IntervalSet

[概要](docs/IntervalSet.md)

[`IntervalSet`](docs/IntervalSet.md#コンストラクタ)、[`Node`](docs/IntervalSet.md#node)、[`iterator`](docs/IntervalSet.md#node)、[`begin`](docs/IntervalSet.md#値と区間の検索)、[`end`](docs/IntervalSet.md#値と区間の検索)、[`get`](docs/IntervalSet.md#値と区間の検索)、[`lower_bound`](docs/IntervalSet.md#値と区間の検索)、[`get_val`](docs/IntervalSet.md#値と区間の検索)、[`operator[]`](docs/IntervalSet.md#値と区間の検索)、[`covered(p)`](docs/IntervalSet.md#値と区間の検索)、[`same`](docs/IntervalSet.md#値と区間の検索)、[`covered(l, r)`](docs/IntervalSet.md#covered区間)、[`get_mex`](docs/IntervalSet.md#get_mex)、[`insert`](docs/IntervalSet.md#insert--erase--update)、[`erase`](docs/IntervalSet.md#insert--erase--update)、[`update`](docs/IntervalSet.md#insert--erase--update)、[`InvertibleDel`](docs/IntervalSet.md#コールバック)、[`add`](docs/IntervalSet.md#コールバック)、[`del`](docs/IntervalSet.md#コールバック)、[`operator<<`](docs/IntervalSet.md#ストリーム出力)

### OrderStatisticTree

[概要](docs/OrderStatisticTree.md)

[`indexed_set`](docs/OrderStatisticTree.md#コンストラクタ)、[`indexed_multiset`](docs/OrderStatisticTree.md#コンストラクタ)、[`kth`](docs/OrderStatisticTree.md#共通の操作)、[`operator[]`](docs/OrderStatisticTree.md#共通の操作)、[`rank`](docs/OrderStatisticTree.md#共通の操作)、[`size`](docs/OrderStatisticTree.md#共通の操作)、[`empty`](docs/OrderStatisticTree.md#共通の操作)、[`clear`](docs/OrderStatisticTree.md#共通の操作)、[`contains`](docs/OrderStatisticTree.md#indexed_set)、[`insert`](docs/OrderStatisticTree.md#indexed_set)、[`erase`](docs/OrderStatisticTree.md#indexed_set)、[`find`](docs/OrderStatisticTree.md#indexed_set)、[`begin`](docs/OrderStatisticTree.md#indexed_set)、[`end`](docs/OrderStatisticTree.md#indexed_set)、[`find_by_order`](docs/OrderStatisticTree.md#indexed_set)、[`order_of_key`](docs/OrderStatisticTree.md#indexed_set)、[`insert（多重集合）`](docs/OrderStatisticTree.md#indexed_multiset)、[`erase_one`](docs/OrderStatisticTree.md#indexed_multiset)、[`erase_all`](docs/OrderStatisticTree.md#indexed_multiset)、[`rank_upper`](docs/OrderStatisticTree.md#indexed_multiset)、[`count`](docs/OrderStatisticTree.md#indexed_multiset)

### compress

[概要](docs/compress.md)

[`compress`](docs/compress.md#compress)

### segtree_beats

[概要](docs/segtreebeats.md)

[`segtree_beats`](docs/segtreebeats.md#コンストラクタ)、[`op`](docs/segtreebeats.md#型と演算)、[`e`](docs/segtreebeats.md#型と演算)、[`mapping`](docs/segtreebeats.md#型と演算)、[`composition`](docs/segtreebeats.md#型と演算)、[`id`](docs/segtreebeats.md#型と演算)、[`fail`](docs/segtreebeats.md#fail更新結果の判定)、[`set`](docs/segtreebeats.md#set--get)、[`get`](docs/segtreebeats.md#set--get)、[`prod`](docs/segtreebeats.md#prod--all_prod)、[`all_prod`](docs/segtreebeats.md#prod--all_prod)、[`apply`](docs/segtreebeats.md#apply)、[`max_right`](docs/segtreebeats.md#max_right--min_left)、[`min_left`](docs/segtreebeats.md#max_right--min_left)

### sparse_table

[概要](docs/sparse_table.md)

[`sparse_table`](docs/sparse_table.md#コンストラクタ--build)、[`build`](docs/sparse_table.md#コンストラクタ--build)、[`prod`](docs/sparse_table.md#prod--size)、[`size`](docs/sparse_table.md#prod--size)

### typical_nodes

[概要](docs/typical_nodes.md)

[`RMin`](docs/typical_nodes.md#構築方法)、[`RMax`](docs/typical_nodes.md#構築方法)、[`RMinMax`](docs/typical_nodes.md#構築方法)、[`RSum`](docs/typical_nodes.md#構築方法)、[`RAddRSum`](docs/typical_nodes.md#構築方法)、[`RChminChmaxRS`](docs/typical_nodes.md#構築方法)、[`from`](docs/typical_nodes.md#構築方法)、[`F::chmin`](docs/typical_nodes.md#rchminchmaxrs-の操作)、[`F::chmax`](docs/typical_nodes.md#rchminchmaxrs-の操作)、[`F::add`](docs/typical_nodes.md#rchminchmaxrs-の操作)

### Mo's Algorithm

[概要](docs/Mo%27s_Algorithm.md)

[`Mo`](docs/Mo%27s_Algorithm.md#コンストラクタ)、[`Query`](docs/Mo%27s_Algorithm.md#コンストラクタ)、[`solve`](docs/Mo%27s_Algorithm.md#solve)、[`add_left`](docs/Mo%27s_Algorithm.md#solve)、[`add_right`](docs/Mo%27s_Algorithm.md#solve)、[`erase_left`](docs/Mo%27s_Algorithm.md#solve)、[`erase_right`](docs/Mo%27s_Algorithm.md#solve)、[`out`](docs/Mo%27s_Algorithm.md#solve)

### HilbertOrder

[概要](docs/HilbertOrder.md)

[`HilbertOrder`](docs/HilbertOrder.md#hilbertorder)

## 文字列

### Aho_Corasick

[概要](docs/Aho_Corasick.md)

[`Aho_Corasick`](docs/Aho_Corasick.md#コンストラクタ--add--build)、[`Aho_Corasick_26`](docs/Aho_Corasick.md#コンストラクタ--add--build)、[`add`](docs/Aho_Corasick.md#コンストラクタ--add--build)、[`build`](docs/Aho_Corasick.md#コンストラクタ--add--build)、[`go`](docs/Aho_Corasick.md#go)、[`search`](docs/Aho_Corasick.md#search)、[`Match`](docs/Aho_Corasick.md#search)、[`Node`](docs/Aho_Corasick.md#状態の参照)、[`nodes`](docs/Aho_Corasick.md#状態の参照)、[`words`](docs/Aho_Corasick.md#状態の参照)、[`has_build`](docs/Aho_Corasick.md#状態の参照)、[`fail`](docs/Aho_Corasick.md#状態の参照)、[`out_link`](docs/Aho_Corasick.md#状態の参照)、[`end_idx`](docs/Aho_Corasick.md#状態の参照)、[`next`](docs/Aho_Corasick.md#状態の参照)、[`ch`](docs/Aho_Corasick.md#状態の参照)、[`SIGMA`](docs/Aho_Corasick.md#状態の参照)、[`to`](docs/Aho_Corasick.md#状態の参照)

## 数論

### Euclid

[概要](docs/Euclid.md)

[`gcd`](docs/Euclid.md#gcd)、[`lcm`](docs/Euclid.md#lcm)

### Sieve_of_Eratosthenes

[概要](docs/Sieve_of_Eratosthenes.md)

[`Sieve_of_Eratosthenes`](docs/Sieve_of_Eratosthenes.md#sieve_of_eratosthenes)

### SmallestPrimeFactor

[概要](docs/SmallestPrimeFactor.md)

[`spf_init`](docs/SmallestPrimeFactor.md#spf_init)、[`spf`](docs/SmallestPrimeFactor.md#spf_init)、[`prime_factors`](docs/SmallestPrimeFactor.md#prime_factors)

### prime_factors

[概要](docs/prime_factors.md)

[`prime_factors`](docs/prime_factors.md#prime_factors)

### divisors

[概要](docs/divisors.md)

[`divisors`](docs/divisors.md#divisors)

### factorial

[概要](docs/factorial.md)

[`fact_init`](docs/factorial.md#fact_init)、[`fact`](docs/factorial.md#fact_init)、[`invf`](docs/factorial.md#fact_init)、[`comb`](docs/factorial.md#comb)

### isqrt

[概要](docs/isqrt.md)

[`isqrt`](docs/isqrt.md#isqrt)

### mod_pow

[概要](docs/mod_pow.md)

[`mod_pow`](docs/mod_pow.md#mod_pow)

## 多項式・形式的冪級数

### FPS

[概要](docs/FPS.md)

[`FPS`](docs/FPS.md#コンストラクタ)、[`operator+`](docs/FPS.md#四則演算)、[`operator-`](docs/FPS.md#四則演算)、[`operator*`](docs/FPS.md#四則演算)、[`operator/（スカラー）`](docs/FPS.md#四則演算)、[`operator+=`](docs/FPS.md#四則演算)、[`operator-=`](docs/FPS.md#四則演算)、[`operator*=`](docs/FPS.md#四則演算)、[`operator/=`](docs/FPS.md#四則演算)、[`operator/（FPS）`](docs/FPS.md#級数としての除算)、[`inv`](docs/FPS.md#inv)、[`log`](docs/FPS.md#log)、[`exp`](docs/FPS.md#exp)、[`pow`](docs/FPS.md#pow)、[`diff`](docs/FPS.md#diff)、[`integral`](docs/FPS.md#integral)、[`poly_div`](docs/FPS.md#poly_div--poly_quotient--poly_modulo)、[`poly_quotient`](docs/FPS.md#poly_div--poly_quotient--poly_modulo)、[`poly_modulo`](docs/FPS.md#poly_div--poly_quotient--poly_modulo)、[`multipoint_evaluation`](docs/FPS.md#multipoint_evaluation)、[`weighted_power_sum`](docs/FPS.md#weighted_power_sum)

### arbitrary_mod_convolution

[概要](docs/arbitrary_mod_convolution.md)

[`arbitrary_convolution`](docs/arbitrary_mod_convolution.md#arbitrary_convolution)

## 探索

### Meguru_method

[概要](docs/Meguru_method.md)

[`Meguru_method（整数）`](docs/Meguru_method.md#整数版)、[`Meguru_method（実数）`](docs/Meguru_method.md#実数版)

## 共通テンプレート

[概要](template/README.md)

**abbreviation.hpp**：[`ll`](template/README.md#abbreviationhpp)、[`ull`](template/README.md#abbreviationhpp)、[`V`](template/README.md#abbreviationhpp)、[`VV`](template/README.md#abbreviationhpp)、[`vi`](template/README.md#abbreviationhpp)、[`vl`](template/README.md#abbreviationhpp)、[`vd`](template/README.md#abbreviationhpp)、[`vs`](template/README.md#abbreviationhpp)、[`vc`](template/README.md#abbreviationhpp)、[`vb`](template/README.md#abbreviationhpp)、[`vvi`](template/README.md#abbreviationhpp)、[`vvl`](template/README.md#abbreviationhpp)、[`vvc`](template/README.md#abbreviationhpp)、[`matrix`](template/README.md#abbreviationhpp)、[`tensor`](template/README.md#abbreviationhpp)、[`si`](template/README.md#abbreviationhpp)、[`sl`](template/README.md#abbreviationhpp)、[`mi`](template/README.md#abbreviationhpp)、[`ml`](template/README.md#abbreviationhpp)、[`minpq`](template/README.md#abbreviationhpp)、[`mint`](template/README.md#abbreviationhpp)、[`vm`](template/README.md#abbreviationhpp)、[`vvm`](template/README.md#abbreviationhpp)、[`USE_DYNAMIC_MOD`](template/README.md#abbreviationhpp)

**constexpr.hpp**：[`INF`](template/README.md#constexprhpp)、[`LINF`](template/README.md#constexprhpp)、[`EPS`](template/README.md#constexprhpp)、[`MOD`](template/README.md#constexprhpp)、[`el`](template/README.md#constexprhpp)、[`spa`](template/README.md#constexprhpp)、[`ascii_lowercase`](template/README.md#constexprhpp)、[`ascii_uppercase`](template/README.md#constexprhpp)、[`DIR4`](template/README.md#constexprhpp)、[`DIR8`](template/README.md#constexprhpp)、[`DIR_KNIGHT`](template/README.md#constexprhpp)

**pair_overload.hpp**：[`dot`](template/README.md#pair_overloadhpp)、[`pl`](template/README.md#pair_overloadhpp)、[`pi`](template/README.md#pair_overloadhpp)、[`vp`](template/README.md#pair_overloadhpp)、[`operator+`](template/README.md#pair_overloadhpp)、[`operator-`](template/README.md#pair_overloadhpp)、[`operator*`](template/README.md#pair_overloadhpp)

**iostream_overload.hpp**：[`operator>>`](template/README.md#iostream_overloadhpp)、[`operator<<`](template/README.md#iostream_overloadhpp)、[`zip`](template/README.md#iostream_overloadhpp)

**util_func.hpp**：[`yn`](template/README.md#util_funchpp)、[`chmax`](template/README.md#util_funchpp)、[`chmin`](template/README.md#util_funchpp)、[`popcnt`](template/README.md#util_funchpp)、[`bitwid`](template/README.md#util_funchpp)、[`ctz`](template/README.md#util_funchpp)

**scanl**：[`scanl`](template/README.md#scanl)

**preprocessor.hpp**：[`all`](template/README.md#preprocessorhpp)、[`rall`](template/README.md#preprocessorhpp)、[`call`](template/README.md#preprocessorhpp)、[`each`](template/README.md#preprocessorhpp)、[`each2`](template/README.md#preprocessorhpp)、[`rep`](template/README.md#preprocessorhpp)、[`repr`](template/README.md#preprocessorhpp)、[`reg`](template/README.md#preprocessorhpp)、[`regr`](template/README.md#preprocessorhpp)、[`Yes`](template/README.md#preprocessorhpp)、[`No`](template/README.md#preprocessorhpp)、[`fls`](template/README.md#preprocessorhpp)、[`debug`](template/README.md#preprocessorhpp)、[`eps`](template/README.md#preprocessorhpp)、[`Equals`](template/README.md#preprocessorhpp)、[`MAX`](template/README.md#preprocessorhpp)、[`MIN`](template/README.md#preprocessorhpp)、[`BIT`](template/README.md#preprocessorhpp)、[`between`](template/README.md#preprocessorhpp)
