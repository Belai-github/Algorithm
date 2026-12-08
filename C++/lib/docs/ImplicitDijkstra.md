# ImplicitDijkstra

状態から次の状態を生成する関数を使い、始点から到達できる状態を最短距離の非減少順に列挙します。遷移を前もってグラフに登録する必要がないため、頂点に「アイテム取得済み」などの情報を組み合わせた状態も扱えます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "ImplicitDijkstra.hpp"
```

## API

```cpp
template <class T, bool UNIQUE_PATH = false, class State, class F>
vector<pair<T, State>> ImplicitDijkstraSequence(State start, F expand, int limit = -1);
```

`expand(u)` は `pair<State, T>` として分解できる要素の範囲を返します。各要素は遷移先と遷移コストの組です。コストは非負とし、距離の加算が `T` に収まるようにします。`State` には順序比較が必要です。

戻り値の各要素は距離と状態の組です。`start` も距離 0 の要素として含まれます。`limit > 0` なら先頭から最大 `limit` 件を返します。`limit <= 0` なら探索を最後まで行います。制限なしで使う場合は探索が有限回で終わる必要があります。

`UNIQUE_PATH == true` は始点から各状態への経路が一意な場合に使います。このとき距離表を使わず、生成した遷移をすべてキューに積みます。複数の経路があると同じ状態を複数回返すことがあり、閉路があると探索が終わらないことがあります。

**計算量**　実際に列挙した遷移数を `E` として O((E + 1) log(E + 2))。`expand` の実行時間は別途加算します。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "ImplicitDijkstra.hpp"

int main() {
    using State = pair<int, bool>;
    auto expand = [](State s) -> vector<pair<State, long long>> {
        auto [u, has_item] = s;
        if (u == 0 && !has_item) return {{{0, true}, 0}, {{1, false}, 5}};
        if (u == 0) return {{{1, true}, 1}};
        return {};
    };

    auto states = ImplicitDijkstraSequence<long long>(State{0, false}, expand, 3);
    assert((states.back() == pair<long long, State>{1, {1, true}}));
}
```
