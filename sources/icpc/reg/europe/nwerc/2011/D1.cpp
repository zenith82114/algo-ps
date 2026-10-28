/*
 * ICPC, Regionals, Europe, Northwestern Europe Regional Contest, NWERC 2011
 * D. Piece it together
 * QOJ 4773
 *
 * 2-SAT
 * Date: 2026.10.27
 */

#include<bits/stdc++.h>
#include"library/two_sat.hpp"
using namespace std;

char f[500][500];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int n, m; cin >> n >> m;
        int white = 0, black = 0;
        for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            cin >> f[i][j];
            if (f[i][j] == 'W') ++white;
            if (f[i][j] == 'B') ++black;
        }

        if (white != 2*black) { cout << "NO\n"; continue; }

        two_sat sat(2*n*m);

        auto DOWN  = [n, m](int i, int j) { return 2*(i*m + j) + 1; };
        auto RIGHT = [n, m](int i, int j) { return 2*(i*m + j) + 2; };

        for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            if (f[i][j] == 'B') {
                if (i > 0) {
                    sat.add_clause( DOWN(i-1, j),  DOWN(i, j));
                    sat.add_clause(-DOWN(i-1, j), -DOWN(i, j));
                }
                if (j > 0) {
                    sat.add_clause( RIGHT(i, j-1),  RIGHT(i, j));
                    sat.add_clause(-RIGHT(i, j-1), -RIGHT(i, j));
                }
            }

            else if (f[i][j] == 'W') {
                vector<int> v { DOWN(i, j), RIGHT(i, j) };
                if (i > 0) v.emplace_back(DOWN(i-1, j));
                if (j > 0) v.emplace_back(RIGHT(i, j-1));

                for (size_t a =   0; a < v.size(); ++a)
                for (size_t b = a+1; b < v.size(); ++b) {
                    sat.add_clause(-v[a], -v[b]);
                }
            }
        }

        for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            if (f[i][j] == '.') {
                sat.add_clause(-DOWN(i, j), -DOWN(i, j));
                sat.add_clause(-RIGHT(i, j), -RIGHT(i, j));
            }
            else if (f[i][j] == 'B') {
                if (i == 0) sat.add_clause(DOWN(i, j), DOWN(i, j));
                if (j == 0) sat.add_clause(RIGHT(i, j), RIGHT(i, j));
                if (i+1 == n || f[i+1][j] != 'W')
                    sat.add_clause(-DOWN(i, j), -DOWN(i, j));
                if (j+1 == m || f[i][j+1] != 'W')
                    sat.add_clause(-RIGHT(i, j), -RIGHT(i, j));
            }
            else {
                if (i+1 == n || f[i+1][j] != 'B')
                    sat.add_clause(-DOWN(i, j), -DOWN(i, j));
                if (j+1 == m || f[i][j+1] != 'B')
                    sat.add_clause(-RIGHT(i, j), -RIGHT(i, j));
            }
        }

        cout << (sat.solve().empty() ? "NO\n" : "YES\n");
    }

    return 0;
}
