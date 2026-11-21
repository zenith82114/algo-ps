/*
 * UCPC 2019 F. 공의 합집합
 * BOJ 17378
 *
 * convex hull, calculus
 * Date: 2024.1.28
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using mint = modint<int(1e9)+7>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<pair<ll, ll> > sph(n);
    for (auto& [x, r] : sph) cin >> x >> r;
    sort(sph.begin(), sph.end());

    auto chk = [&] (int i, int j, int k) {
        auto [xi, ri] = sph[i]; ll yi = ri*ri - xi*xi;
        auto [xj, rj] = sph[j]; ll yj = rj*rj - xj*xj;
        auto [xk, rk] = sph[k]; ll yk = rk*rk - xk*xk;
        return (yj-yk)*(xj-xi) <= (yi-yj)*(xk-xj);
    };

    vector<int> h; int sz = 0;
    for (int i = 0; i < n; ++i) {
        if (sz > 0 && sph[h[sz-1]].first == sph[i].first) {
            h.pop_back(); --sz;
        }
        while (sz > 1 && chk(h[sz-2], h[sz-1], i)) {
            h.pop_back(); --sz;
        }
        h.emplace_back(i); ++sz;
    }

    auto lt_cx = [&] (ll x, int i, int j) {
        auto [xi, ri] = sph[i];
        auto [xj, rj] = sph[j];
        return 2*x*(xj-xi) < ri*ri - rj*rj - xi*xi + xj*xj;
    };

    mint ans;
    for (auto it = h.begin(); it != h.end(); ++it) {
        int j = *it;
        auto [xj, rj] = sph[j];
        mint sj, ej;
        if (it != h.begin()) {
            int i = *prev(it);
            auto [xi, ri] = sph[i];
            if (lt_cx(xj + rj, i, j)) continue;
            if (lt_cx(xj - rj, i, j)) {
                sj = ri*ri - rj*rj - xi*xi + xj*xj;
                sj /= 2*(xj - xi);
            } else sj = xj - rj;
        } else sj = xj - rj;
        if (next(it) != h.end()) {
            int k = *next(it);
            auto [xk, rk] = sph[k];
            if (!lt_cx(xj - rj, j, k)) continue;
            if (!lt_cx(xj + rj, j, k)) {
                ej = rj*rj - rk*rk - xj*xj + xk*xk;
                ej /= 2*(xk - xj);
            } else ej = xj + rj;
        } else ej = xj + rj;

        ans += (ej - sj)*(rj*rj - xj*xj);
        ans += (ej*ej - sj*sj)*xj;
        ans -= (ej.pow(3) - sj.pow(3))/3;
    }
    cout << ans;
    return 0;
}
