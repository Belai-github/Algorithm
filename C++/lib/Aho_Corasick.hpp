#ifndef ALGORITHM_LIB_AHO_CORASICK_HPP
#define ALGORITHM_LIB_AHO_CORASICK_HPP 1

// ――――――――――――――――――――――――――――――――――――――――――――――――――――――――
//  Aho-Corasick
// ――――――――――――――――――――――――――――――――――――――――――――――――――――――――

struct Aho_Corasick {
    struct Node {
        int idx = 0;

        char ch;

        unordered_map<char, int> next;

        int fail = 0;

        int out_link = 0;

        int end_idx = -1;

        Node() : Node('^') {
        }

        Node(char c) : Node(0, c) {
        }

        Node(int idx, char c) : idx(idx), ch(c) {
        }
    };

    vector<Node> nodes;

    vector<string> words;

    bool has_build = false;

    Aho_Corasick() : Aho_Corasick(vector<string>{}) {
    }

    Aho_Corasick(const vector<string>& patterns) {
        nodes.emplace_back(Node());  // root
        words.reserve(patterns.size());
        for (const string& s : patterns) this->add(s);
        build();
    }

    void add(const string& s) {
        assert(!has_build);
        int v = 0;
        for (char c : s) {
            auto it = nodes[v].next.find(c);
            if (it == nodes[v].next.end()) {
                int nx = (int)nodes.size();
                nodes[v].next.emplace(c, nx);
                nodes.emplace_back(Node((int)nodes.size(), c));
                v = nx;
            } else {
                v = it->second;
            }
        }
        nodes[v].end_idx = (int)words.size();
        words.push_back(s);
    }

    void build() {
        assert(!has_build);
        has_build = true;
        queue<int> que;

        // root の子は fail=0, out_link=0
        for (const auto& [c, nx] : nodes[0].next) {
            nodes[nx].fail = 0;
            nodes[nx].out_link = 0;
            que.push(nx);
        }

        while (!que.empty()) {
            int v = que.front();
            que.pop();
            for (const auto& [c, nx] : nodes[v].next) {
                int p = nodes[v].fail;
                while (p > 0 && !nodes[p].next.contains(c)) p = nodes[p].fail;
                if (nodes[p].next.contains(c)) p = nodes[p].next[c];

                nodes[nx].fail = p;
                nodes[nx].out_link = (nodes[p].end_idx != -1) ? p : nodes[p].out_link;

                que.push(nx);
            }
        }
    }

    int go(int v, char c) const {
        assert(has_build);
        while (v > 0 && !nodes[v].next.contains(c)) v = nodes[v].fail;
        if (nodes[v].next.contains(c)) v = nodes[v].next.at(c);
        return v;
    }

    struct Match {
        int word_id;
        int l;
        int r;
    };

    vector<Match> search(const string& text) const {
        assert(has_build);
        vector<Match> res;
        int v = 0;

        for (int i = 0; i < (int)text.size(); ++i) {
            v = go(v, text[i]);

            // v 自身が終端
            if (nodes[v].end_idx >= 0) {
                int id = nodes[v].end_idx;
                int r = i + 1, l = r - (int)words[id].size();
                res.push_back(Match{.word_id = id, .l = l, .r = r});
            }

            // 終端だけ辿る
            for (int u = nodes[v].out_link; u != 0; u = nodes[u].out_link) {
                int id = nodes[u].end_idx;
                int r = i + 1, l = r - (int)words[id].size();
                res.push_back(Match{.word_id = id, .l = l, .r = r});
            }
        }
        return res;
    }

    template <class F>
    void search(const string& text, F&& on_match) const {
        assert(has_build);
        int v = 0;

        for (int i = 0; i < (int)text.size(); ++i) {
            v = go(v, text[i]);

            if (nodes[v].end_idx >= 0) {
                int id = nodes[v].end_idx;
                int r = i + 1, l = r - (int)words[id].size();
                on_match(id, l, r);
            }
            for (int u = nodes[v].out_link; u != 0; u = nodes[u].out_link) {
                int id = nodes[u].end_idx;
                int r = i + 1, l = r - (int)words[id].size();
                on_match(id, l, r);
            }
        }
    }
};

struct Aho_Corasick_26 {
    static constexpr int SIGMA = 26;

    static int to(char c) {
        return c - 'a';
    }

    struct Node {
        int idx = 0;

        array<int, SIGMA> next;

        int fail = 0;

        int out_link = 0;

        int end_idx = -1;

        Node() : Node(0) {
        }

        explicit Node(int idx) : idx(idx) {
            next.fill(-1);
        }
    };

    vector<Node> nodes;

    vector<string> words;

    bool has_build = false;

    Aho_Corasick_26() {
        nodes.emplace_back(Node(0));
    }

    explicit Aho_Corasick_26(const vector<string>& patterns) : Aho_Corasick_26() {
        words.reserve(patterns.size());
        for (const auto& s : patterns) add(s);
        build();
    }

    void add(const string& s) {
        assert(!has_build);
        int v = 0;
        for (char ch : s) {
            int c = to(ch);
            if (nodes[v].next[c] == -1) {
                int nx = (int)nodes.size();
                nodes[v].next[c] = nx;
                nodes.emplace_back(Node(nx));
            }
            v = nodes[v].next[c];
        }
        nodes[v].end_idx = (int)words.size();
        words.push_back(s);
    }

    void build() {
        assert(!has_build);
        has_build = true;
        queue<int> q;

        // root の遷移を埋める（無ければ root へ）+ 直下の fail/out_link 初期化
        for (int c = 0; c < SIGMA; ++c) {
            int nx = nodes[0].next[c];
            if (nx == -1) {
                nodes[0].next[c] = 0;
            } else {
                nodes[nx].fail = 0;
                nodes[nx].out_link = 0;
                q.push(nx);
            }
        }

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            int f = nodes[v].fail;
            nodes[v].out_link = (nodes[f].end_idx != -1) ? f : nodes[f].out_link;

            for (int c = 0; c < SIGMA; ++c) {
                int nx = nodes[v].next[c];
                if (nx == -1) {
                    // DFA 化：未遷移は fail 先の遷移にフォールバック
                    nodes[v].next[c] = nodes[f].next[c];
                    continue;
                }
                nodes[nx].fail = nodes[f].next[c];
                q.push(nx);
            }
        }
    }

    int go(int v, char ch) const {
        assert(has_build);
        return nodes[v].next[to(ch)];
    }

    struct Match {
        int word_id;
        int l;
        int r;
    };

    vector<Match> search(const string& text) const {
        assert(has_build);
        vector<Match> res;
        int v = 0;

        for (int i = 0; i < (int)text.size(); ++i) {
            v = go(v, text[i]);

            if (nodes[v].end_idx >= 0) {
                int id = nodes[v].end_idx;
                int r = i + 1, l = r - (int)words[id].size();
                res.push_back(Match{.word_id = id, .l = l, .r = r});
            }
            for (int u = nodes[v].out_link; u != 0; u = nodes[u].out_link) {
                int id = nodes[u].end_idx;
                int r = i + 1, l = r - (int)words[id].size();
                res.push_back(Match{.word_id = id, .l = l, .r = r});
            }
        }
        return res;
    }

    template <class F>
    void search(const string& text, F&& on_match) const {
        assert(has_build);
        int v = 0;

        for (int i = 0; i < (int)text.size(); ++i) {
            v = go(v, text[i]);

            if (nodes[v].end_idx >= 0) {
                int id = nodes[v].end_idx;
                int r = i + 1, l = r - (int)words[id].size();
                on_match(id, l, r);
            }
            for (int u = nodes[v].out_link; u != 0; u = nodes[u].out_link) {
                int id = nodes[u].end_idx;
                int r = i + 1, l = r - (int)words[id].size();
                on_match(id, l, r);
            }
        }
    }
};

#endif  // ALGORITHM_LIB_AHO_CORASICK_HPP
