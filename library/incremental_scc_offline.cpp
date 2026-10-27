#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<998244353>;

struct scc_graph {
    int n;
    vector<int> dirty;  // O(m) total work per recursion level
    vector<vector<int>> adj;
    vector<int> ord, low, stc;
    vector<char> on_stc;
    vector<int> scc;
    int scc_cnt;

    scc_graph(int n)
    : n(n), adj(n), ord(n, 0), low(n), on_stc(n, 0), scc(n) {}

    void clear() {
        for (int x : dirty) adj[x].clear(), ord[x] = 0;
        dirty.clear();
    }

    void add_edge(int x, int y) {
        adj[x].push_back(y);
        dirty.push_back(x);
        dirty.push_back(y);
    }

    void dfs(int x, int& clk) {
        ord[x] = low[x] = ++clk;
        stc.push_back(x); on_stc[x] = 1;

        for (int y : adj[x]) {
            if (!ord[y]) {
                dfs(y, clk);
                low[x] = min(low[x], low[y]);
            }
            else if (on_stc[y]) {
                low[x] = min(low[x], ord[y]);
            }
        }
        if (ord[x] == low[x]) {
            while (stc.back() != x) {
                int y = stc.back();
                stc.pop_back(); on_stc[y] = 0;
                scc[y] = scc_cnt;
            }
            stc.pop_back(); on_stc[x] = 0;
            scc[x] = scc_cnt;
            ++scc_cnt;
        }
    }

    void find_sccs() {
        int clk = 0;
        scc_cnt = 0;
        for (int x : dirty) if (!ord[x]) dfs(x, clk);
    }
};

struct offline_incremental_scc {
    int n, m;
    vector<ii> que;
    vector<mint> ans;
    union_find dsu;
    scc_graph gph;
    vector<mint> w_scc;
    mint total;

    offline_incremental_scc(int n, const vector<mint>& w)
    : n(n), dsu(n), gph(n), w_scc(w), total(0) {}

    // Computes ans[s..e), given that:
    // dsu is currently representing SCC status for que[0..s), and
    // qid are exactly {i : \max(i, time when que[i] is absorbed in a SCC) is in [s, e)}.
    void dnc(int s, int e, const vector<int>& qid) {
        if (s == m) return;

        if (s+1 == e) {
            for (int i : qid) {
                auto [x, y] = que[i];
                x = dsu.root(x), y = dsu.root(y);
                if (x != y) {
                    total += w_scc[x] * w_scc[y];
                    dsu.merge(x, y);
                    w_scc[dsu.root(x)] = w_scc[x] + w_scc[y];
                }
            }
            ans[s] = total;
            return;
        }

        gph.clear();
        int mid = (s + e)/2;
        for (int i : qid) {
            if (i >= mid) break;
            auto [x, y] = que[i];
            x = dsu.root(x), y = dsu.root(y);
            gph.add_edge(x, y);
        }
        gph.find_sccs();

        vector<int> qid1, qid2;
        for (int i : qid) {
            if (i >= mid) qid2.push_back(i);
            else {
                auto [x, y] = que[i];
                x = dsu.root(x), y = dsu.root(y);
                (gph.scc[x] == gph.scc[y] ? qid1 : qid2).push_back(i);
            }
        }
        dnc(s, mid, qid1);
        dnc(mid, e, qid2);
    }

    // ans[i] := \sum_{x < y} sc(x, y)*w[x]*w[y]
    //              considering the arcs que[0..i] (inclusive)
    // where sc(x, y) = 1 iff x, y belong to same SCC, 0 otherwise.
    // O(n + m log m \alpha(n)).
    void solve() {
        m = que.size();
        ans.resize(m);
        vector<int> qid(m);
        iota(begin(qid), end(qid), 0);
        dnc(0, m+1, qid);    // time m := infty
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<mint> w(n); for (mint& wi : w) cin >> wi;
    offline_incremental_scc solver(n, w);
    while (m--) {
        int x, y; cin >> x >> y;
        solver.que.emplace_back(x, y);
    }

    solver.solve();
    for (const mint& ansi : solver.ans) cout << ansi << '\n';

    return 0;
}
