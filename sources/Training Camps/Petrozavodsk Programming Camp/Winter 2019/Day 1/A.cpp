/*
 * Petrozavodsk Programming Camp, Winter 2019, Day 1: 300iq Contest
 * A. Angle Beats
 * QOJ 12211
 *
 * general maximum matching
 * Date: 2026.9.21
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

char c[100][101];

vector<int> gph[20004];
array<int, 20004> match, vis, orig, par, upd;
int tag = 0;

int lca(int x, int y) {
    ++tag;
    while (!x || upd[x] != tag) {
        if (x) {
            upd[x] = tag;
            x = orig[par[match[x]]];
        }
        swap(x, y);
    }
    return x;
}

void blossom(int x, int y, int a, queue<int>& q) {
    while (orig[x] != a) {
        par[x] = y; y = match[x];
        if (vis[y] == 1) { q.push(y); vis[y] = 0; }
        orig[x] = orig[y] = a;
        x = par[y];
    }
}

bool bfs(int u) {
    iota(begin(orig), end(orig), 0);
    vis.fill(-1); vis[u] = 0;
    queue<int> q; q.push(u);

    while (!q.empty()) {
        int x = q.front(); q.pop();

        for (int y : gph[x]) {
            if (vis[y] == -1) {
                par[y] = x; vis[y] = 1;
                if (!match[y]) {
                    while (y) {
                        int py = par[y];
                        int ny = match[py];
                        match[y] = py; match[py] = y;
                        y = ny;
                    }
                    return true;
                }
                q.push(match[y]); vis[match[y]] = 0;
            }
            else if (vis[y] == 0 && orig[x] != orig[y]) {
                int a = lca(orig[x], orig[y]);
                blossom(x, y, a, q);
                blossom(y, x, a, q);
            }
        }
    }
    return false;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    for (int i = 0; i < n; ++i)
    for (int j = 1; j <= m; ++j) cin >> c[i][j];

    for (int i = 0; i < n; ++i)
    for (int j = 1; j <= m; ++j) if (c[i][j] != '.') {
        int x1 = i*m + j;
        int x2 = x1 + n*m;

        gph[x1].push_back(x2); gph[x2].push_back(x1);

        int d[] {0,1,0,-1,0};
        for (int k = 0; k < 4; ++k) {
            int ni = i + d[k], nj = j + d[k+1];
            if (ni < 0 || n == ni || nj < 1 || m < nj) continue;
            if (c[ni][nj] != '.') continue;
            int y = ni*m + nj;

            if (c[i][j] == '+') {
                gph[x1].push_back(y); gph[y].push_back(x1);
                gph[x2].push_back(y); gph[y].push_back(x2);
            } else if (i != ni) {
                gph[x1].push_back(y); gph[y].push_back(x1);
            } else {
                gph[x2].push_back(y); gph[y].push_back(x2);
            }
        }
    }

    match.fill(0);
    upd.fill(0);
    for (int i = 0; i < n; ++i)
    for (int j = 1; j <= m; ++j) {
        int x1 = i*m + j;
        int x2 = x1 + n*m;

        if (!match[x1]) bfs(x1);
        if (c[i][j] != '.' && !match[x2]) bfs(x2);
    }

    for (int i = 0; i < n; ++i)
    for (int j = 1; j <= m; ++j) if (c[i][j] == '+' || c[i][j] == '*') {
        int x1 = i*m + j;
        int x2 = x1 + n*m;

        if (match[x1] && match[x2] && match[x1] != x2) {
            int y1 = match[x1], y2 = match[x2];
            bool used[128] {};

            for (int u : {x1, y1, y2}) {
                int ii = (u-1)/m;
                int jj = u - ii*m;

                int d[] {0,1,0,-1,0};
                for (int k = 0; k < 4; ++k) {
                    int ni = ii + d[k], nj = jj + d[k+1];
                    if (ni < 0 || ni == n || nj < 1 || nj > m) continue;

                    if (isalpha(c[ni][nj])) used[(int)c[ni][nj]] = true;
                }
            }

            int r = 'a'; while (used[r]) ++r;

            for (int u : { x1, y1, y2 }) {
                int ii = (u-1)/m;
                int jj = u - ii*m;

                c[ii][jj] = r;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 1; j <= m; ++j) cout << c[i][j];
        cout << '\n';
    }
    return 0;
}
