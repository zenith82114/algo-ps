/*
 * ICPC, World Finals, ACM-ICPC World Finals 2011
 * F. Machine Works
 * BOJ 4220
 *
 * DP, convex hull trick, Li Chao tree
 * Date: 2026.12.25
 */

#include<bits/stdc++.h>
#include"library/li_chao_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc = 0;
    for (int n, C, D; cin >> n >> C >> D && (n || C || D);) {
        vector<int> d(n+1), P(n+1), R(n+1), G(n+1);
        for (int i = 1; i <= n; ++i) {
            cin >> d[i] >> P[i] >> R[i] >> G[i];
        }

        vector<ll> dp(n+1, -1); dp[0] = C;
        li_chao_tree<true> lct(0, 1e9+1);
        lct.insert(C, 0);

        vector<int> ord(n); iota(ord.begin(), ord.end(), 1);
        sort(ord.begin(), ord.end(), [&](int i, int j) {
            return d[i] < d[j];
        });
        for (int l = 0, r = 0; l < n; l = r) {
            for (; r < n && d[ord[l]] == d[ord[r]]; ++r) {
                int i = ord[r];
                dp[i] = lct.query(d[i]) - P[i];
            }
            for (int k = l; k < r; ++k) {
                int i = ord[k];
                if (dp[i] >= 0) {
                    lct.insert(dp[i] + R[i] - G[i]*ll(d[i]+1), G[i]);
                }
            }
        }

        cout << "Case "<<(++tc)<<": "<< lct.query(D+1) << '\n';
    }
    return 0;
}
