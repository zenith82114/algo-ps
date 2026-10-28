/*
 * Petrozavodsk Programming Camp, Winter 2019, Day 1: 300iq Contest
 * A. Angle Beats
 * QOJ 12211
 *
 * general maximum matching
 * Date: 2026.10.10
 */

#include<bits/stdc++.h>
#include"library/general_matching.hpp"
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

char c[100][100];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j) cin >> c[i][j];

    gm_graph gph(2*n*m);

    for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j) if (c[i][j] != '.') {
        int x1 = i*m + j;
        int x2 = x1 + n*m;

        gph.add_edge(x1, x2);

        int d[] {0,1,0,-1,0};
        for (int k = 0; k < 4; ++k) {
            int ni = i + d[k], nj = j + d[k+1];
            if (ni < 0 || n == ni || nj < 0 || m == nj) continue;
            if (c[ni][nj] != '.') continue;
            int y = ni*m + nj;

            if (c[i][j] == '+') gph.add_edge(x1, y), gph.add_edge(x2, y);
            else if (i != ni)   gph.add_edge(x1, y);
            else                                     gph.add_edge(x2, y);
        }
    }

    gph.maximum_matching();
    const auto& mate = gph.mate;

    for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j) if (c[i][j] == '+' || c[i][j] == '*') {
        int x1 = i*m + j;
        int x2 = x1 + n*m;

        if (mate[x1] != -1 && mate[x2] != -1 && mate[x1] != x2) {
            int y1 = mate[x1], y2 = mate[x2];
            bool used[128] {};

            for (int u : {x1, y1, y2}) {
                int ii = u/m, jj = u%m;

                int d[] {0,1,0,-1,0};
                for (int k = 0; k < 4; ++k) {
                    int ni = ii + d[k], nj = jj + d[k+1];
                    if (ni < 0 || ni == n || nj < 0 || nj == m) continue;

                    if (isalpha(c[ni][nj])) used[(int)c[ni][nj]] = true;
                }
            }

            int r = 'a'; while (used[r]) ++r;

            for (int u : { x1, y1, y2 }) c[u/m][u%m] = r;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) cout << c[i][j];
        cout << '\n';
    }
    return 0;
}
