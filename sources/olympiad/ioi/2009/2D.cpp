/*
 * International Olympiad in Informatics, IOI 2009, Day 2
 * D. Salesman
 * QOJ 12792
 *
 * DP, segment tree
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
constexpr int MAXL = 5e5+4;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, U, D, S; cin >> N >> U >> D >> S;
    struct fair { int t, l, m; };
    vector<fair> f(N);
    for (auto& [t, l, m] : f) cin >> t >> l >> m;
    sort(f.begin(), f.end(), [] (const fair& f1, const fair& f2) {
        return f1.t != f2.t ? f1.t < f2.t : f1.l < f2.l;
    });

    vector<int> dp(N), dp_u(N), dp_d(N);
    segment_tree<int, ranges::max, integral_constant<int, int(-2e9)>{}> segt_u(MAXL), segt_d(MAXL);
    segt_u.set(S, -U * S);
    segt_d.set(S, D * S);

    for (int i = 0, j = 0; i < N; i = ++j) {
        while (j+1 < N && f[i].t == f[j+1].t) j++;

        for (int k = i; k <= j; ++k) {
            const auto& [t, l, m] = f[k];
            dp[k] = m + max(segt_u.prod(l+1, MAXL) + U * l,
                            segt_d.prod(1, l+1)    - D * l);
        }
        dp_u[j] = dp[j];
        for (int k = j-1; k >= i; --k) {
            dp_u[k] = max(dp[k], dp_u[k+1] - U * (f[k+1].l - f[k].l) + f[k].m);
        }
        dp_d[i] = dp[i];
        for (int k = i+1; k <= j; ++k) {
            dp_d[k] = max(dp[k], dp_d[k-1] - D * (f[k].l - f[k-1].l) + f[k].m);
        }

        for (int k = i; k <= j; ++k) {
            int l = f[k].l;
            dp[k] = max({ dp[k], dp_u[k], dp_d[k] });
            segt_u.set(l, dp[k] - U * l);
            segt_d.set(l, dp[k] + D * l);
        }
    }

    cout << max(segt_u.prod(S+1, MAXL) + U * S,
                segt_d.prod(1, S+1)    - D * S) << '\n';
    return 0;
}
