/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Seoul 2022
 * C. Empty Quadrilaterals
 * BOJ 26104
 *
 * angular sort, two pointers
 * Date: 2026.11.25
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ii = pair<int, int>;

using point = vec2<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    if (n < 4) { cout << 0; return 0; }
    vector<point> p(n);
    for (auto& x : p) cin >> x;

    ull sum = 0, ccv = 0;

    for (int i = 0; i < n; ++i) {
        vector<point> q; q.reserve(n-1);
        for (int j = 0; j < n; ++j) if (j != i) q.push_back(p[j] - p[i]);
        sort_by_argument(q);
        int m = n-1;

        for (int j = 0; j < m; ++j) {
            auto v = q[j];
            vector<point> L, R;
            point s;    // minimizer of abs(angle(0, v, s)) so far

            auto nxt = [m](int k) { return (k+1)%m; };
            auto prv = [m](int k) { return (k+m-1)%m; };

            for (int k = nxt(j); k != j && ccw(v, q[k]) > 0; k = nxt(k)) {
                if (L.empty() || ccw(v, s, q[k]) > 0) {
                    L.push_back(q[k]);
                    s = q[k];
                }
            }

            for (int k = prv(j); k != j && ccw(v, q[k]) < 0; k = prv(k)) {
                if (R.empty() || ccw(v, s, q[k]) < 0) {
                    R.push_back(q[k]);
                    s = q[k];
                }
            }
            reverse(R.begin(), R.end());

            sum += L.size() * R.size();

            for (size_t l = 0, r = 0; l < L.size(); ++l) {
                while (r < R.size() && ccw(L[l], R[r]) > 0) ++r;
                ccv += r;
            }
        }
    }

    ull cvx = (sum - 2*ccv) / 4;
    cout << (cvx + ccv);
    return 0;
}
