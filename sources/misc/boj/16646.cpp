/*
 * 제1회 키파컵
 * G. Game with Polynomials
 * BOJ 16646
 *
 * polynomial Taylor shift, root finding
 * Date: 2026.12.29
 */

#include<bits/stdc++.h>
#include"library/combinatorics.hpp"
#include"library/modint.hpp"
#include"library/polynomial.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using mint = modint<int(1e9)+7>;
using poly = vector<mint>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    binomial_mod_prime<mint> binom;

    auto nonzeros = [&](const poly& P) {
        int nz = 0;
        for (auto p : P) if (p != 0) ++nz;
        return nz;
    };

    int n; cin >> n;
    poly Q(n+1);
    for (int i = n; i >= 0; --i) cin >> Q[i];

    int k = 1;
    while (1<<k < n+1) ++k;
    {
        int nz = nonzeros(Q);
        if (nz <= k) {
            cout << nz << ' ' << 0 << '\n';
            for (int i = 0; i <= n; ++i) {
                if (Q[i] != 0) cout << Q[i] << ' ' << i << '\n';
            }
            return 0;
        }
    }

    int r = max(0, n - k*k);
    int m = n - r;
    poly H(m+1);    // r-th derivative of Q
    if (!r) H = Q;
    else {
        mint v(1);
        for (int i = 1; i <= r; ++i) v *= i;
        for (int i = 0; i <= m; ++i) {
            H[i] = v * Q[i + r];
            v *= i+1 + r; v /= i+1;
        }
    }

    for (int j = 1; j <= k; ++j) {
        poly F(j+1);
        for (int i = 0; i <= j; ++i) F[i] = H[i + m - j] * binom(i + m - j, i);
        auto roots = roots_mod_prime(F);

        for (auto c : roots) {
            auto G = taylor_shift(H, c);
            if (nonzeros(G) > k) continue;
            auto P = taylor_shift(Q, c);
            if (int nz = nonzeros(P); nz <= k) {
                cout << nz << ' ' << -c << '\n';
                for (int i = 0; i <= n; ++i) {
                    if (P[i] != 0) cout << P[i] << ' ' << i << '\n';
                }
                return 0;
            }
            assert(false);
        }
    }
    assert(false);
    return 0;
}
