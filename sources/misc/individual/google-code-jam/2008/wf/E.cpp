/*
 * Google Code Jam 2008 World Finals
 * E. The Year of Code Jam
 * QOJ 5787
 *
 * max-flow min-cut duality
 * Date: 2026.11.6
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ii = pair<int, int>;

char a[52][52];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int TC; cin >> TC;
    for (int tc = 1; tc <= TC; ++tc) {
        memset(a, '.', sizeof a);
        int n, m; cin >> n >> m;
        for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) cin >> a[i][j];

        n += 2; m += 2;
        max_flow<int> mf(n*m + 2);

        for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            if (((i^j)&1) && a[i][j] != '?') a[i][j] ^= ('#' ^ '.');
        }

        const int S = n*m, T = S+1;

        for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            int x = i*m + j;

            if (a[i][j] == '#') mf.add_edge(S, x, INT32_MAX);
            if (a[i][j] == '.') mf.add_edge(x, T, INT32_MAX);

            const int dt[] = {0,1,0,-1,0};

            for (int k = 0; k < 4; ++k) {
                int ii = i + dt[k], jj = j + dt[k+1];
                if (ii < 0 || n <= ii || jj < 0 || m <= jj) continue;
                int y = ii*m + jj;
                mf.add_edge(x, y, 1);
            }
        }

        int ans = 2*n*m - n - m - mf.flow(S, T);
        cout << "Case #"<<tc<<": "<< ans << '\n';
    }

    return 0;
}
