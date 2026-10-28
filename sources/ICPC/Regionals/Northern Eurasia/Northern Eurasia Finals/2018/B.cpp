/*
 * ICPC, Regionals, Northern Eurasia, Northern Eurasia Finals 2018
 * B. Bimatching
 * QOJ 5390
 *
 * general maximum matching
 * Date: 2026.10.10
 */

#include<bits/stdc++.h>
#include"library/general_matching.hpp"
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int n, m; cin >> n >> m;
        gm_graph gph(2*n + m);

        for (int i = 0; i < n; ++i) {
            gph.add_edge(i, n + i);

            string s; cin >> s;
            for (int j = 0; j < m; ++j) if (s[j] == '1') {
                gph.add_edge(i, 2*n + j);
                gph.add_edge(n + i, 2*n + j);
            }
        }

        cout << (gph.maximum_matching() - n) << '\n';
    }
}
