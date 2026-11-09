/*
 * Croatian Highschool Competitions in Informatics, 2009, Croatian Olympiad in Informatics 2009
 * B. OTOCI (offline)
 * QOJ 18854
 *
 * HLD, disjoint sets, segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
#include"library/unionfind.hpp"
using namespace std;
constexpr int MAXN = 3e4+4;

array<vector<int>, MAXN> adj;
array<int, MAXN> dep, par, sz, chtop, chdep, ord;

int dfs(int px, int x) {
    dep[x] = dep[px] + 1;
    par[x] = px;
    sz[x] = 1;
    for (int y : adj[x]) if (y != px) sz[x] += dfs(x, y);
    return sz[x];
}

void hld(int x, int ci, int cd, int& clk) {
    chtop[x] = ci;
    chdep[x] = cd;
    ord[x] = clk++;

    int hy = 0;
    for (int y : adj[x]) {
        if (y != par[x] && sz[hy] < sz[y]) hy = y;
    }
    if (hy) hld(hy, ci, cd, clk);
    for (int y : adj[x]) {
        if (y != par[x] && y != hy) hld(y, y, cd+1, clk);
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<int> val(N+1);
    for (int x = 1; x <= N; ++x) cin >> val[x];

    int M; cin >> M;
    struct query { int op, a, b; };
    vector<query> queries(M);

    {
        union_find dsu(N+1);
        for (auto& [op, a, b] : queries) {
            string str;
            cin >> str >> a >> b;
            switch (str[0]) {
                case 'b':
                    op = 0;
                    if (!dsu.same(a, b)) {
                        dsu.merge(a, b);
                        adj[a].push_back(b);
                        adj[b].push_back(a);
                    }
                    break;
                case 'p':
                    op = 1;
                    break;
                case 'e':
                    op = 2;
            }
        }
    }

    dep[0] = 0;
    sz.fill(0);
    for (int x = 1; x <= N; ++x) if (!sz[x]) dfs(0, x);
    ord.fill(0);
    int clk = 0;
    for (int x = 1; x <= N; ++x) if (!ord[x]) hld(x, x, 0, clk);

    union_find dsu(N+1);
    segment_tree<int, plus{}, integral_constant<int, 0>{}> segt(N);
    for (int x = 1; x <= N; ++x) segt.set(ord[x], val[x]);

    for (auto [op, a, b] : queries) {
        switch (op) {
            case 0:
                if (!dsu.same(a, b)) cout << "yes\n", dsu.merge(a, b);
                else cout << "no\n";
                break;
            case 1:
                segt.set(ord[a], b);
                break;
            case 2:
                if (dsu.same(a, b)) {
                    int ans = 0;
                    while (chtop[a] != chtop[b]) {
                        if (chdep[a] > chdep[b]) swap(a, b);
                        ans += segt.prod(ord[chtop[b]], ord[b]+1);
                        b = par[chtop[b]];
                    }
                    if (dep[a] > dep[b]) swap(a, b);
                    ans += segt.prod(ord[a], ord[b]+1);
                    cout << ans << '\n';
                }
                else cout << "impossible\n";
                break;
            default: break;
        }
    }

    return 0;
}
