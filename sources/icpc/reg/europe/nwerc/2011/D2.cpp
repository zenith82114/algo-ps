/*
 * ICPC, Regionals, Europe, Northwestern Europe Regional Contest, NWERC 2011
 * D. Piece it together
 * QOJ 4773
 *
 * bipartite matching
 * Date: 2026.10.28
 */

#include<bits/stdc++.h>
#include"library/bipartite_matching.hpp"
using namespace std;

char f[500][500];
bitset<250'000> chk;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    constexpr int di[] {-1,1,0,0}, dj[] {0,0,-1,1};

    int tc; cin >> tc;
    while (tc--) {
        int n, m; cin >> n >> m;

        vector<int> black;
        for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            cin >> f[i][j];
            int x = i*m + j;
            if (f[i][j] == 'B') black.emplace_back(x);
        }
        if (black.empty()) { cout << "NO\n"; continue; }

        bool ans = true;

        for (int PARITY : {0, 1}) {
            bipartite_matching gph(n*m, n*m);
            chk.reset();
            size_t white = 0;

            for (int x : black) {
                int i = x/m, j = x%m;
                for (int k = 0; k < 4; ++k) {
                    int ni = i + di[k], nj = j + dj[k];
                    if (ni < 0 || ni == n || nj < 0 || nj == m) continue;
                    if ((ni&1) == PARITY && f[ni][nj] == 'W') {
                        int nx = ni*m + nj;
                        if (!chk[nx]) {
                            chk[nx] = true;
                            ++white;
                        }
                        gph.add_edge(x, nx);
                    }
                }
            }
            if (white != black.size()) { ans = false; break; }

            if (gph.max_matching().size() != black.size()) { ans = false; break; }
        }

        cout << (ans? "YES\n" : "NO\n");
    }

    return 0;
}
