/*
 * ICPC, Regionals, Asia Pacific, Korea, Seoul Nationalwide Internet Competition 2024
 * G. New Megacity
 * BOJ 32824
 *
 * MST, bridge detection
 * Date: 2026.12.21
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;

struct edge {
    int x, y, w, id;
    bool operator<(const edge& o) const { return w < o.w; }
};

vector<ii> adj[MAXN];
int ord[MAXN], low[MAXN];

void dfs(int pe, int x, int& clk, vector<int>& br) {
    ord[x] = low[x] = ++clk;
    for (const auto& [y, id] : adj[x]) if (id != pe) {
        if (!ord[y]) {
            dfs(id, y, clk, br);
            low[x] = min(low[x], low[y]);
            if (ord[x] < low[y]) br.push_back(id);
        } else {
            low[x] = min(low[x], ord[y]);
        }
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<edge> edg(m);
    for (int i = 0; i < m; ++i) {
        auto& [x, y, w, id] = edg[i];
        cin >> x >> y >> w; id = i;
    }
    sort(edg.begin(), edg.end());
    vector<int> ans(m);

    union_find dsu(n+1);
    vector<int> dirty;

    for (int l = 0, r = 0; l < m; l = r) {
        for (; r < m && edg[l].w == edg[r].w; ++r) {
            auto& [x, y, _, id] = edg[r];
            if (dsu.same(x, y)) ans[id] = 3;
            else {
                ans[id] = 2;
                x = dsu.root(x); y = dsu.root(y);
                adj[x].emplace_back(y, id);
                adj[y].emplace_back(x, id);
                ord[x] = ord[y] = 0;
                dirty.push_back(x); dirty.push_back(y);
            }
        }

        int clk = 0;
        vector<int> br;
        for (int x : dirty) if (!ord[x]) dfs(-1, x, clk, br);
        for (int id : br) ans[id] = 1;

        for (int x : dirty) adj[x].clear();
        dirty.clear();

        for (int j = l; j < r; ++j) {
            auto& [x, y, _, id] = edg[j];
            dsu.merge(x, y);
        }
    }

    for (int a : ans) cout << a << '\n';
    return 0;
}
