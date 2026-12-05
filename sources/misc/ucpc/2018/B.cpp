/*
 * UCPC 2018
 * B. 쉬운 최단경로 문제
 * BOJ 15939
 *
 * geometry
 * Date: 2026.12.4
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> p(n); for (auto& a : p) cin >> a;

    auto F = [&](point s) {
        vector<int> F(n);
        for (int i = 0, j = 1; i < n; ++i) {
            j = max(j, i+1);
            while (j+1 < i + n && ccw(p[i], p[(j+1)%n], s) > 0) ++j;
            F[i] = j - i;
        }
        return F;
    };

    auto E = [&](const vector<int>& F) {
        ll cur = 0;
        for (int i = 0; i < n; ++i) cur += max(0, n-1 - i - F[i]);
        ll best = cur;
        for (int i = 0; i < n-1; ++i) {
            cur += 2*F[i] - n + 1;
            best = min(best, cur);
        }
        return best;
    };

    int q; cin >> q;
    while (q--) {
        point s, t; cin >> s >> t;
        bool s_in = inside_convex(p, s) > 0;
        bool t_in = inside_convex(p, t) > 0;
        if (!s_in && !t_in) { cout << "0\n"; continue; }

        if (!s_in) swap(s, t), swap(s_in, t_in);
        if (t_in) {
            auto Fs = F(s), Ft = F(t);
            auto Es = E(Fs), Et = E(Ft);
            ll D = 0;
            for (int i = 0; i < n; ++i) D += abs(Fs[i] - Ft[i]);
            D /= 2;
            cout << min(D, Es + Et) << '\n';
        } else {
            cout << E(F(s)) << '\n';
        }
    }

    return 0;
}
