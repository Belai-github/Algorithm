// ――――――――――――――――――――――――――――――――
// IntervalSet
// ――――――――――――――――――――――――――――――――
/**
 * @brief 値付き区間を std::set で管理するデータ構造
 *
 * @details
 * 互いに重ならない半開区間 [l, r) を管理する。
 * 各区間は左端 l、右端 r、区間内の共通の値 val を持つ。
 * 隣接する区間の値が等しい場合は、一つの区間に結合する。
 * 区間の挿入・削除・代入および点検索に対応する。
 *
 * @tparam T 区間端点の型（int, long long など）
 * @tparam VAL 区間に割り当てる値の型（デフォルト: long long）
 * @tparam InvertibleDel コールバックの動作モード
 *   - true:  保存区間の追加・削除を通知する（デフォルト）。
 *   - false: erase 時に実際に削除される部分だけを通知する。
 *
 * @par コンストラクタ
 * @code{.cpp}
 * IntervalSet<int> s1;                    // 空集合
 * IntervalSet<int, long long> s2(-1);     // 未被覆部分の値を -1 にする
 * IntervalSet<int, long long, false> s3;  // 非可逆削除版
 *
 * vector<long long> v = {1, 1, 2, 2, 3};
 * IntervalSet<int> s4(v);                 // 配列から初期化
 * IntervalSet<int, long long, false> s5(v, -1);
 * @endcode
 *
 * 配列から初期化すると、[0, v.size()) 全体が被覆される。
 * 上の例では [0, 2):1, [2, 4):2, [4, 5):3 が保存される。
 * identity は未被覆の点に対して返す値であり、
 * デフォルトは VAL() である。
 * identity と等しい値を持つ区間も被覆区間として扱う。
 *
 * @par API
 * M を現在の保存区間数、k を更新で処理する区間数とする。
 *
 * | API | 意味 | 計算量 |
 * |---|---|---|
 * | IntervalSet(identity) | 空集合から初期化 | O(1) |
 * | IntervalSet(v, identity) | 配列の連続する同値要素を区間に圧縮 | O(v.size()) |
 * | begin(), end() | 区間集合のイテレータ | O(1) |
 * | get(p) | p を含む区間のイテレータ。存在しなければ end() | O(log(M+2)) |
 * | lower_bound(p) | p を含む区間、または p より右側の最初の区間。存在しなければ end() | O(log(M+2)) |
 * | get_val(p) | p の値。未被覆なら identity | O(log(M+2)) |
 * | operator[](p) | get_val(p) と同じ | O(log(M+2)) |
 * | covered(p) | p が被覆されているか | O(log(M+2)) |
 * | covered(l, r) | [l, r) が単一の保存区間に含まれるか | O(log(M+2)) |
 * | same(p, q) | p, q が同一の保存区間に属するか | O(log(M+2)) |
 * | get_mex(p = 0) | p 以上の mex（値を区別しない整数集合として使う場合） | O(log(M+2)) |
 * | insert(l, r) | [l, r) に VAL() を代入 | 償却 O(log(M+2) + k) |
 * | erase(l, r) | [l, r) を未被覆にする | 償却 O(log(M+2) + k) |
 * | update(l, r, val) | [l, r) に val を代入 | 償却 O(log(M+2) + k) |
 *
 * 空間計算量は O(M)。
 * 上記の計算量にはコールバックの実行時間を含まない。
 *
 * @par コールバック
 * insert, erase, update には、末尾の引数として
 * 関数オブジェクト add, del を指定できる。
 *
 * @code{.cpp}
 * ins.insert(l, r, add, del);
 * ins.erase(l, r, add, del);
 * ins.update(l, r, val, add, del);
 * @endcode
 *
 * 各関数の呼び出し形式は次のとおり。
 *
 * @code{.cpp}
 * void add(T l, T r, VAL val);
 * void del(T l, T r, VAL val);
 * @endcode
 *
 * - InvertibleDel == true:
 *   保存区間を削除するときに del、追加するときに add を呼ぶ。
 *   区間を分割する際には元の区間全体に del を呼び、
 *   残存する区間に add を呼ぶ。
 *   add と del は互いに逆操作である必要がある。
 *
 * - InvertibleDel == false:
 *   erase では実際に失われる部分にだけ del を呼ぶ。
 *   残存する部分に add や del は呼ばない。
 *   このため、削除された要素の個数や XOR などを集計できる。
 *   ただし update, insert では同値区間の結合に伴って
 *   更新範囲外の区間にも add や del を呼ぶ場合がある。
 *
 * コールバックを省略した場合は、何も行わない関数が使われる。
 * コンストラクタからコールバックは呼ばれない。
 *
 * @par 制約・注意事項
 * - C++17 以上を使用する。
 * - 全区間は半開区間 [l, r) として扱う。
 * - insert, erase, update には l < r を満たす区間を渡す。
 * - 現実装では負の座標での動作を保証しない。
 *   非負整数を区間端点として使用することを推奨する。
 * - VAL はコピー、等値比較、デフォルト構築が可能であり、
 *   整数リテラル 0 から暗黙に変換できる型を使用する。
 * - insert が代入する値は identity ではなく VAL() である。
 * - update は区間加算ではなく区間代入である。
 * - erase は値の代入ではなく、区間そのものの削除である。
 * - covered(l, r) は単一の保存区間による被覆を判定する。
 *   異なる値を持つ複数の区間による被覆は判定しない。
 *   ただし l == r の場合は true を返す。
 * - same(p, q) は両点が未被覆の場合でも false を返す。
 * - get_mex は隣接する被覆区間が結合されていることを前提とする。
 *   値が異なる隣接区間がある場合、正しい mex を返さないことがある。
 * - 更新によって削除されたノードのイテレータは無効になる。
 * - コールバック内から同じ IntervalSet を変更しない。
 * - 配列から初期化する場合、要素数は int の範囲内とし、
 *   その端点を T で表現できる必要がある。
 *
 * @see https://github.com/drken1215/algorithm/blob/master/tests/OtherAlgorithmExamples/DataStructure/intervals_set.cpp
 * @see https://github.com/drken1215/algorithm/blob/master/tests/OtherAlgorithmExamples/DataStructure/intervals_set_with_noninvertible_del.cpp
 *
 * @par 使用例
    yukicoder No.3017 交互浴 https://yukicoder.me/problems/no/3017
    InvertibleDel = true

    @code{.cpp}
    long long res = 0;
    auto add = [&](long long l, long long r, long long val) -> void {
    res += (r - l) * val;
    };
    auto del = [&](long long l, long long r, long long val) -> void {
    res -= (r - l) * val;
    };
    IntervalSet<long long, long long> ins;
    for (int iter = 0; iter < N; iter++) {
    cin >> H;
        if (iter % 2 == 0) ins.update(0, H, 1, add, del);
        else ins.update(0, H, 0, add, del);
        cout << res << '\n';
    }
    @endcode

 * @par 使用例
    CPSCO 2019 Session 1 E - Exclusive OR Queries https://atcoder.jp/contests/cpsco2019-s1/tasks/cpsco2019_s1_e
    InvertibleDel = false

    @code{.cpp}
    long long res = 0, num = 0;
    auto add = [&](long long l, long long r, long long val) -> void {};
    auto del = [&](long long l, long long r, long long val) -> void {
        for (long long k = l; k < r; k++) res ^= k, num++;
    };
    IntervalSet<long long, long long, false> ins;
    for (auto val : se) ins.update(val, val + 1, 1);
    while (Q--) {
        cin >> L >> R >> X;
        R++;
        res = 0, num = 0;
        ins.erase(L, R, add, del);
        cout << res << '\n';
        int exist = ins.covered(X);
        if ((num + exist) % 2 == 1) ins.update(X, X + 1, 1);
        else ins.erase(X, X + 1);
    }
    @endcode
 */
template <class T, class VAL = long long, bool InvertibleDel = true>
struct IntervalSet {
    struct Node {
        T l, r;
        VAL val;
        Node(const T& l, const T& r, const VAL& val) : l(l), r(r), val(val) {
        }
        constexpr bool operator<(const Node& rhs) const {
            if (l != rhs.l)
                return l < rhs.l;
            else
                return r < rhs.r;
        }
        friend ostream& operator<<(ostream& s, const Node& e) {
            return s << "([" << e.l << ", " << e.r << "): " << e.val << ")";
        }
    };

    // internal values
    const VAL identity;
    set<Node> S;

    // constructor
    IntervalSet(const VAL& identity = VAL()) : identity(identity) {
    }
    IntervalSet(const vector<VAL>& v, const VAL& identity = VAL()) : identity(identity) {
        vector<Node> vec;
        for (int l = 0; l < (int)v.size();) {
            int r = l;
            while (r < (int)v.size() && v[r] == v[l]) r++;
            vec.emplace_back(l, r, v[l]);
            l = r;
        }
        S = set<Node>(vec.begin(), vec.end());
    }

    // get the basic iterators
    constexpr typename set<Node>::iterator begin() {
        return S.begin();
    }
    constexpr typename set<Node>::iterator end() {
        return S.end();
    }

    // get the iterator of interval which contains p
    // not exist -> S.end()
    constexpr typename set<Node>::iterator get(const T& p) {
        auto it = S.upper_bound(Node(p, numeric_limits<T>::max(), 0));
        if (it == S.begin()) return S.end();
        it = prev(it);
        if (it->l <= p && p < it->r)
            return it;
        else
            return S.end();
    }

    // get the leftist iterator of interval which contains value >= p
    constexpr typename set<Node>::iterator lower_bound(const T& p) {
        auto it = get(p);
        if (it != S.end()) return it;
        return S.upper_bound(Node(p, numeric_limits<T>::max(), 0));
    }

    // exist the interval which contains p: true, [l, r): true
    constexpr bool covered(const T& p) {
        auto it = get(p);
        if (it != S.end())
            return true;
        else
            return false;
    }
    constexpr bool covered(const T& l, const T& r) {
        assert(l <= r);
        if (l == r) return true;
        auto it = get(l);
        if (it != S.end() && r <= it->r)
            return true;
        else
            return false;
    }

    // is p, q in same interval?
    constexpr bool same(const T& p, const T& q) {
        if (!covered(p) || !covered(q)) return false;
        return get(p) == get(q);
    }

    // get the value of interval which contains p
    // not exist -> identity
    constexpr VAL get_val(const T& p) {
        auto it = get(p);
        if (it != S.end())
            return it->val;
        else
            return identity;
    }
    VAL operator[](const T& p) {
        return get_val(p);
    }

    // get mex (>= p)
    constexpr T get_mex(const T& p = 0) {
        auto it = S.upper_bound(Node(p, numeric_limits<T>::max(), 0));
        if (it == S.begin()) return p;
        it = prev(it);
        if (it->l <= p && p < it->r)
            return it->r;
        else
            return p;
    }

    // update [l, r) with value val / insert [l, r)
    // del: reflect effects of interval-delete
    // add: reflect effects of interval-add
    // InvertibleDel == true: add and del must be inverse operations
    template <class ADDFUNC, class DELFUNC>
    void update(T l, T r, const VAL& val, const ADDFUNC& add, const DELFUNC& del) {
        auto it = S.lower_bound(Node(l, 0, val));
        while (it != S.end() && it->l <= r) {
            if (it->l == r) {
                if (it->val == val) {
                    if constexpr (InvertibleDel) {
                        r = it->r;
                        del(it->l, it->r, it->val);
                    } else {
                        del(r, it->r, val);
                        r = it->r;
                    }
                    it = S.erase(it);
                }
                break;
            }
            if (it->r <= r) {
                del(it->l, it->r, it->val);
                it = S.erase(it);
            } else {
                if (it->val == val) {
                    r = it->r;
                    del(it->l, it->r, it->val);
                    it = S.erase(it);
                } else {
                    Node node = *it;
                    if constexpr (InvertibleDel) {
                        del(it->l, it->r, it->val);
                    } else {
                        del(it->l, r, it->val);
                    }
                    it = S.erase(it);
                    it = S.emplace_hint(it, r, node.r, node.val);
                    if constexpr (InvertibleDel) {
                        add(it->l, it->r, it->val);
                    }
                }
            }
        }
        if (it != S.begin()) {
            it = prev(it);
            if (it->r == l) {
                if (it->val == val) {
                    l = it->l;
                    del(it->l, it->r, it->val);
                    it = S.erase(it);
                }
            } else if (l < it->r) {
                if (it->val == val) {
                    l = min(l, it->l);
                    r = max(r, it->r);
                    del(it->l, it->r, it->val);
                    it = S.erase(it);
                } else {
                    if (r < it->r) {
                        it = S.emplace_hint(next(it), r, it->r, it->val);
                        if constexpr (InvertibleDel) {
                            add(it->l, it->r, it->val);
                        }
                        it = prev(it);
                    }
                    Node node = *it;
                    if constexpr (InvertibleDel) {
                        del(it->l, it->r, it->val);
                    } else {
                        del(l, min(r, it->r), it->val);
                    }
                    it = S.erase(it);
                    it = S.emplace_hint(it, node.l, l, node.val);
                    if constexpr (InvertibleDel) {
                        add(it->l, it->r, it->val);
                    }
                }
            }
        }
        if (it != S.end()) it = next(it);
        if constexpr (InvertibleDel) {
            it = S.emplace_hint(it, l, r, val);
            add(it->l, it->r, it->val);
        } else {
            add(l, r, val);
            S.emplace_hint(it, l, r, val);
        }
    }
    void update(const T& l, const T& r, const VAL& val) {
        update(
            l, r, val,
            [](T, T, VAL) {
            },
            [](T, T, VAL) {
            });
    }
    template <class ADDFUNC, class DELFUNC>
    void insert(T l, T r, const ADDFUNC& add, const DELFUNC& del) {
        update(l, r, VAL(), add, del);
    }
    void insert(const T& l, const T& r) {
        update(
            l, r, VAL(),
            [](T, T, VAL) {
            },
            [](T, T, VAL) {
            });
    }

    // erase [l, r)
    // del: reflect effects of interval-delete
    // add: reflect effects of interval-add
    // InvertibleDel == true: add and del must be inverse operations
    template <class ADDFUNC, class DELFUNC>
    void erase(T l, T r, const ADDFUNC& add, const DELFUNC& del) {
        auto it = S.lower_bound(Node(l, 0, VAL()));
        // COUT(*it);
        while (it != S.end() && it->l <= r) {
            if (it->l == r) break;
            if (it->r <= r) {
                del(it->l, it->r, it->val);
                it = S.erase(it);
            } else {
                Node node = *it;
                if constexpr (InvertibleDel) {
                    del(it->l, it->r, it->val);
                } else {
                    del(it->l, r, it->val);
                }
                it = S.erase(it);
                it = S.emplace_hint(it, r, node.r, node.val);
                if constexpr (InvertibleDel) {
                    add(it->l, it->r, it->val);
                }
            }
        }
        if (it != S.begin()) {
            it = prev(it);
            if (l < it->r) {
                if (r < it->r) {
                    it = S.emplace_hint(next(it), r, it->r, it->val);
                    if constexpr (InvertibleDel) {
                        add(it->l, it->r, it->val);
                    }
                    it = prev(it);
                }
                Node node = *it;
                if constexpr (InvertibleDel) {
                    del(it->l, it->r, it->val);
                } else {
                    del(l, min(r, it->r), it->val);
                }
                it = S.erase(it);
                it = S.emplace_hint(it, node.l, l, node.val);
                if constexpr (InvertibleDel) {
                    add(it->l, it->r, it->val);
                }
                // COUT(*it);
            }
        }
    }
    void erase(const T& l, const T& r) {
        erase(
            l, r,
            [](T, T, VAL) {
            },
            [](T, T, VAL) {
            });
    }

    // debug
    friend ostream& operator<<(ostream& s, const IntervalSet& ins) {
        for (auto e : ins.S) {
            s << "([" << e.l << ", " << e.r << "): " << e.val << ") ";
        }
        return s;
    }
};
