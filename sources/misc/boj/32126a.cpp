/*
 * LG Collegiate Programming Contest (LGCPC) 2024 예선
 * C. 돌고래 사진
 * BOJ 32126
 *
 * maximum flow
 * Date: 2026.12.17
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    const int s = 0, t = n + 2*k + 1;
    max_flow<int> mf(t+1);

    for (int i = 1; i <= n; ++i) {
        mf.add_edge(s, i, 1);
        for (int j = 1; j <= k; ++j) {
            int Mij; cin >> Mij;
            if (Mij) mf.add_edge(i, n+j, 1);
        }
    }
    for (int j = 1; j <= k; ++j) {
        mf.add_edge(n+j, n+k+j, 1);
        mf.add_edge(n+k+j, n+k+j+1, j/2);
    }

    cout << mf.flow(s, t);
    return 0;
}
