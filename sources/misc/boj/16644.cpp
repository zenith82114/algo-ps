/*
 * 제1회 키파컵
 * E. Easy Problem
 * BOJ 16644
 *
 * Mertens function, binary search
 * Date: 2026.12.27
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    ll n; cin >> n;

    if (n < 1000) {
        for (int x = 1;; ++x) if (mu_naive(x)) {
            if (--n == 0) { cout << x; return 0; }
        }
    }

    const long double PI = acosl(-1);
    const ll z = floor((PI*PI/6) * n);
    const ll h = 8 * (isqrt(n) +1);
    const ll L = max(0ll, z - h), R = z + h;    // ans in (L, R]
    const ll B = isqrt(R - L);
    const ll I = max(1ll, ll(floor(pow(L, 0.2))));
    const ll D = isqrt(L/I);
    const auto mu = mobius_function(max(B, D));

    ll QL = 0;
    {
        for (ll d = 1; d <= D; ++d) QL += mu[d] * (L/(d*d));
        auto M(mu);
        partial_sum(M.begin(), M.end(), M.begin());
        vector<ll> Mx(I);
        for (int i = I-1; i >= 1; --i) {
            ll xi = isqrt(L / i);
            Mx[i] = 1;
            for (ll d = 2; d <= xi;) {
                ll v = xi/d;
                ll nd = xi/v;
                Mx[i] -= (nd - d +1) * (v <= D ? M[v] : Mx[i * d*d]);
                d = nd +1;
            }
            QL += Mx[i];
        }
        QL -= (I-1) * M[D];
    }

    vector<pair<ll, ll>> ev;
    {
        for (ll d = B+1; d <= D; ++d) if (mu[d]) {
            for (ll t = (L/(d*d) +1) * d*d; t <= R; t += d*d) {
                ev.emplace_back(t, mu[d]);
            }
        }
        for (ll k = 1; k <= R/((D+1)*(D+1)); ++k) {
            ll ds = max(D, isqrt(L/k)) +1;
            ll de = isqrt(R/k);
            for (ll d = ds; d <= de; ++d) {
                int m = mu_naive(d);
                if (m) ev.emplace_back(k * d*d, m);
            }
        }
        sort(ev.begin(), ev.end());
        for (size_t i = 1; i < ev.size(); ++i) ev[i].second += ev[i-1].second;
    }

    auto Q = [&](ll x) {
        ll ans = QL;
        for (ll d = 1; d <= B; ++d) ans += mu[d] * (x/(d*d) - L/(d*d));
        int lo = -1, hi = ev.size();
        while (lo+1 < hi) {
            int mid = (lo + hi)/2;
            (ev[mid].first <= x ? lo : hi) = mid;
        }
        if (lo > -1) ans += ev[lo].second;
        return ans;
    };

    ll lo = L, hi = R;
    while (lo+1 < hi) {
        ll mid = (lo + hi)/2;
        (Q(mid) < n ? lo : hi) = mid;
    }
    cout << hi;
    return 0;
}
