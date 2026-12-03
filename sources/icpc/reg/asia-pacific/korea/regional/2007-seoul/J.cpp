/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Seoul 2007
 * J. Number (Hard)
 * BOJ 1628, 1659
 *
 * greedy, DP
 * Date: 2026.12.3
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<int> x, c;
    {
        vector<int> S(n), T(m);
        for (int& s : S) cin >> s;  // sorted
        for (int& t : T) cin >> t;  // sorted
        for (int i = 0, j = 0; i < n || j < m;) {
            if (j == m || (i < n && S[i] < T[j])) {
                x.push_back(S[i++]);
                c.push_back(0);
            } else {
                x.push_back(T[j++]);
                c.push_back(1);
            }
        }
    }
    vector<int> d(n+m, INT_MAX);
    {
        int last[2] = {-1, -1};
        for (int i = 0; i < n+m; ++i) {
            int j = last[c[i]^1];
            if (j != -1) d[i] = x[i] - x[j];
            last[c[i]] = i;
        }
        last[0] = last[1] = -1;
        for (int i = n+m-1; i >= 0; --i) {
            int j = last[c[i]^1];
            if (j != -1) d[i] = min(d[i], x[j] - x[i]);
            last[c[i]] = i;
        }
    }
    vector<int> P {0};
    for (int i = 1; i < n+m; ++i) if (c[i] != c[i-1]) P.push_back(i);
    P.push_back(n+m);

    vector<ll> dp {0};
    for (size_t i = 0; i+1 < P.size(); ++i) {
        int L = P[i+1] - P[i];
        int preL = dp.size() - 1;

        vector<ll> A(L+1), B(L+1);
        for (int j = 0; j < L; ++j) {
            A[j+1] = A[j] + d[P[i] + j]       - x[P[i] + j];
            B[j+1] = B[j] + d[P[i] + L-1 - j] + x[P[i] + L-1 - j];
        }

        int lim = min(L, preL);
        vector<ll> H(lim+1);
        H[0] = dp[0];
        for (int j = 1; j <= lim; ++j) H[j] = max(H[j-1], dp[j] + A[j]);

        vector<ll> ndp(L+1);
        for (int j = 0; j <= L; ++j) ndp[j] = B[j] + H[min(preL, L - j)];
        dp = std::move(ndp);
    }

    ll ans = -dp[0]; for (int x : d) ans += x;
    cout << ans;
    return 0;
}
