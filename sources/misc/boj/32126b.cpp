/*
 * LG Collegiate Programming Contest (LGCPC) 2024 예선
 * C. 돌고래 사진
 * BOJ 32126
 *
 * bipartite matching
 * Date: 2026.12.17
 */

#include<bits/stdc++.h>
#include"library/bipartite_matching.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    incremental_bipartite_matching bm(k, n);
    for (int i = 0; i < n; ++i)
    for (int j = 0; j < k; ++j) {
        int m; cin >> m;
        if (m) bm.add_edge(j, i);
    }

    int M = 0, ans = k/2;
    for (int j = k-1; j >= 0; --j) {
        M += bm.match(j);
        ans = min(ans, M + j/2);
    }
    cout << ans;
    return 0;
}
