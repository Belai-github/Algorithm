# ImplicitDijkstra

遷移関数で定義した状態空間を探索し、始点から到達できる状態を最短距離の非減少順に列挙します。

## インクルード

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "ImplicitDijkstra.hpp"
```

## ImplicitDijkstraSequence

```cpp
template <class T, bool UNIQUE_PATH = false, class State, class F>
vector<pair<T, State>> ImplicitDijkstraSequence(State start, F expand, int limit = -1);
```

| 引数・型 | 意味 |
| --- | --- |
| T | 距離・遷移コストの型 |
| State | 状態の型 |
| start | 始点の状態 |
| expand(u) | 遷移先と遷移コストの組（pair<State, T> として分解できる要素）の範囲 |
| limit | 正なら列挙する最大件数。0 以下なら全件 |

**戻り値**：距離と状態の組を距離の非減少順に並べた配列。始点も距離0の要素として含まれます。

**制約**

- 遷移コストは非負。距離の加算結果は T の範囲内。
- State は順序比較可能。
- 件数を制限しない場合は探索が有限回で終了すること。

### UNIQUE_PATH

| 値 | 動作 |
| --- | --- |
| false（既定） | 各状態の最短距離を管理して探索 |
| true | 生成した遷移をすべてキューに追加し、距離表を省略 |

true は始点から各状態への経路が一意な場合に指定します。複数の経路があると同じ状態が複数回列挙され、閉路があると探索が終了しない場合があります。

**計算量**：実際に列挙した遷移数を `E` として O((E + 1) log(E + 2))。`expand` の実行時間は別途加算します。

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
