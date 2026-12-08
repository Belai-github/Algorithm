#ifndef ALGORITHM_LIB_GRAPH_HPP
#define ALGORITHM_LIB_GRAPH_HPP 1

#include "graph/rooted_tree.hpp"

template <bool Directed = false, class Cost = void, bool IsTree = false>
using BasicGraph = graph::BasicGraph<Directed, Cost, IsTree>;

using Graph = BasicGraph<false, void, false>;
using DiGraph = BasicGraph<true, void, false>;
using WGraph = BasicGraph<false, long long, false>;
using WDiGraph = BasicGraph<true, long long, false>;
using Tree = BasicGraph<false, void, true>;
using WTree = BasicGraph<false, long long, true>;

#endif  // ALGORITHM_LIB_GRAPH_HPP
