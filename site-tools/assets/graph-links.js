// Compatibility for links to the former single Graph reference page.
(() => {
  if (!/\/docs\/Graph(?:\/index\.html|\/)?$/.test(window.location.pathname) || !window.location.hash) return;
  let hash;
  try { hash = decodeURIComponent(window.location.hash.slice(1)); }
  catch (_) { return; }
  const links = {
  "1-使い方共通仕様": "#共通仕様",
  "最初の使用例": "#基本的な使い方",
  "コンストラクタ": "../graph/construction/#コンストラクタ",
  "operator": "../graph/construction/#operator",
  "add_edge": "../graph/construction/#add_edge",
  "辺と隣接リストの参照": "../graph/construction/#辺と隣接リストの参照",
  "アルゴリズムの選択": "../graph/shortest_path/#アルゴリズムの選択",
  "bfs": "../graph/shortest_path/#bfs",
  "zero_one_bfs": "../graph/shortest_path/#zero_one_bfs",
  "dijkstra": "../graph/shortest_path/#dijkstra",
  "bellman_ford": "../graph/shortest_path/#bellman_ford",
  "floyd_warshall": "../graph/shortest_path/#floyd_warshall",
  "dag_shortest_path": "../graph/shortest_path/#dag_shortest_path",
  "shortestpathresult": "../graph/search_result/#shortestpathresult",
  "bellmanfordresult": "../graph/search_result/#bellmanfordresult",
  "コールバックの指定方法": "../graph/traversal/#コールバックの指定方法",
  "bfs0-1-bfsdijkstra法のイベント": "../graph/traversal/#bfs0-1-bfsdijkstra法のイベント",
  "呼び出し順": "../graph/traversal/#呼び出し順",
  "bellman-ford法dag最短路のコールバック": "../graph/traversal/#bellman-ford法dag最短路のコールバック",
  "dfs--dfs_all": "../graph/traversal/#dfs--dfs_all",
  "dfsのコールバック": "../graph/traversal/#dfsのコールバック",
  "connected_components": "../graph/analysis/#connected_components",
  "is_tree--validate_tree": "../graph/analysis/#is_tree--validate_tree",
  "is_bipartite": "../graph/analysis/#is_bipartite",
  "find_cycle": "../graph/analysis/#find_cycle",
  "scc": "../graph/analysis/#scc",
  "condensation": "../graph/analysis/#condensation",
  "topological_sort": "../graph/analysis/#topological_sort",
  "lowlink": "../graph/analysis/#lowlink",
  "biconnected_components": "../graph/analysis/#biconnected_components",
  "two_edge_connected_components": "../graph/analysis/#two_edge_connected_components",
  "kruskal": "../graph/analysis/#kruskal",
  "eulerian_trail": "../graph/analysis/#eulerian_trail",
  "reversed": "../graph/analysis/#reversed",
  "rooted": "../graph/rooted_tree/#rooted",
  "基本情報": "../graph/rooted_tree/#基本情報",
  "lca--dist--edge_distance--is_ancestor--on_path": "../graph/rooted_tree/#lca--dist--edge_distance--is_ancestor--on_path",
  "kth_ancestor--jump": "../graph/rooted_tree/#kth_ancestor--jump",
  "path--edge_path": "../graph/rooted_tree/#path--edge_path",
  "in--out--vertex_at--subtree_interval": "../graph/hld/#in--out--vertex_at--subtree_interval",
  "path_segments": "../graph/hld/#path_segments",
  "for_each_path--for_each_subtree": "../graph/hld/#for_each_path--for_each_subtree",
  "virtual_tree": "../graph/hld/#virtual_tree",
  "distance_from": "../graph/tree_analysis/#distance_from",
  "diameter": "../graph/tree_analysis/#diameter",
  "centroids": "../graph/tree_analysis/#centroids",
  "centroid_decomposition": "../graph/tree_analysis/#centroid_decomposition",
  "共通の状態と演算": "../graph/tree_dp/#共通の状態と演算",
  "bottom_up_dp4引数": "../graph/tree_dp/#bottom_up_dp4引数",
  "bottom_up_dp1引数": "../graph/tree_dp/#bottom_up_dp1引数",
  "top_down_dp": "../graph/tree_dp/#top_down_dp",
  "rerooting_dp": "../graph/tree_dp/#rerooting_dp",
  "最短経路数を求める": "../graph/examples/#最短経路数を求める",
  "一部の辺を除外して探索する": "../graph/examples/#一部の辺を除外して探索する",
  "部分木dpと全方位木dpの切り替え": "../graph/examples/#部分木dpと全方位木dpの切り替え",
  "hldとaclのsegtreeによる経路和": "../graph/examples/#hldとaclのsegtreeによる経路和",
  "参考": "../graph/testing/#参考",
  "2-構築と辺の操作": "../graph/construction/",
  "3-探索最短路": "../graph/shortest_path/",
  "4-探索結果型とコールバック": "../graph/search_result/",
  "5-グラフの解析変換": "../graph/analysis/",
  "6-根付き木": "../graph/rooted_tree/",
  "7-木全体の解析": "../graph/tree_analysis/",
  "8-汎用木dp": "../graph/tree_dp/",
  "9-使用例": "../graph/examples/",
  "10-テスト": "../graph/testing/"
};
  if (Object.prototype.hasOwnProperty.call(links, hash)) {
    const base = new URL(window.location.href);
    base.pathname = base.pathname.replace(/(?:\/index\.html|\/)?$/, "/");
    base.hash = "";
    window.location.replace(new URL(links[hash], base.href).href);
  }
})();
