/*
 * Good Bye, BOJ 2022!
 * G. 크루스칼 알고리즘
 * BOJ 27071
 *
 * minimum spanning tree, Kirchhoff's theorem
 * Date: 2024.2.15
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/unionfind.hpp"
using namespace std;

using mint = modint<998244353>;

vector<int> adj[404];
bitset<404> vis;
mint mat[404][404];

void dfs(int x, vector<int>& cc) {
    vis.set(x);
    cc.push_back(x);
    for (int y : adj[x]) if (!vis[y]) dfs(y, cc);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    struct edge { int x, y, w; };
    vector<edge> edges(m);
    for (auto& [x, y, w] : edges) cin >> x >> y >> w;
    sort(edges.begin(), edges.end(), [](const edge& a, const edge& b) {
        return a.w < b.w;
    });

    union_find dsu(n);
    mint ans(1);

    for (int l = 0, r = 0; l < m; l = r) {
        while (r < m && edges[l].w == edges[r].w) ++r;

        vector<int> vtx;

        for (int id = l; id < r; ++id) {
            auto& [x, y, w] = edges[id];
            x = dsu.root(x); y = dsu.root(y);
            adj[x].clear(); adj[y].clear();
            vis.reset(x); vis.reset(y);
            mat[x][x] = 0; mat[y][y] = 0;
            mat[x][y] = 0; mat[y][x] = 0;
        }
        for (int id = l; id < r; ++id) {
            const auto& [x, y, w] = edges[id];
            if (x == y) continue;
            vtx.push_back(x); vtx.push_back(y);
            adj[x].push_back(y);
            adj[y].push_back(x);
            mat[x][x] += 1; mat[y][y] += 1;
            mat[x][y] -= 1; mat[y][x] -= 1;
        }
        sort(vtx.begin(), vtx.end());
        vtx.erase(unique(vtx.begin(), vtx.end()), vtx.end());

        for (int x : vtx) if (!vis[x]) {
            vector<int> cc; dfs(x, cc);
            int dim = cc.size() - 1;    // det of cofactor

            for (int i = 0; i < dim; ++i) {
                int xi = cc[i];
                for (int j = i+1; j < dim; ++j) {
                    int xj = cc[j];
                    mint f = (-mat[xj][xi])/mat[xi][xi];
                    for (int k = i; k < dim; ++k) {
                        int xk = cc[k];
                        mat[xj][xk] += f * mat[xi][xk];
                    }
                }
            }
            for (int i = 0; i < dim; ++i) {
                ans *= mat[cc[i]][cc[i]];
            }
        }

        int cnt = 0;
        for (int id = l; id < r; ++id) {
            const auto& [x, y, w] = edges[id];
            if (!dsu.same(x, y)) dsu.merge(x, y), ++cnt;
        }
        for (int i = 2; i <= cnt; ++i) ans *= i;
    }

    cout << ans;
    return 0;
}
