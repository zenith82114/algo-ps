/*
 * N! mod P (3)
 * BOJ 17468
 *
 * Lagrange interpolation, FFT
 * Date: 2023.6.15
 */

#include<bits/stdc++.h>
#include"library/convolution.hpp"
#include"library/modint.hpp"
using namespace std;

using ll = long long;
using mint = dynamic_modint<0>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    ll N, P; cin >> N >> P;
    mint::set_mod(P);

    ll D = 1;
    while (D*(D + 1) < N) D *= 2;

    vector<mint> fact(4*D + 2);
    fact[0] = 1;
    for (ll i = 1; i < 4*D + 2; ++i) fact[i] = fact[i-1] * i;

    vector<mint> fact_inv(4*D + 2);
    ll j = min(4*D + 1, P - 1);
    fact_inv[j] = fact[j].inv();
    for (ll i = j - 1; i >= 0; --i) fact_inv[i] = fact_inv[i+1] * (i+1);

    vector<mint> inv(4*D + 2);
    for (ll i = 1; i < 4*D + 2; ++i) inv[i] = fact[i-1] * fact_inv[i];

    vector<mint> f(4*D + 2);
    f[0] = 1; f[1] = 2;

    for (ll d = 1; d < D; d *= 2) {
        vector<mint> g(d + 1);
        for (ll i = 0; i <= d; ++i) {
            g[i] = f[i] * fact_inv[i] * fact_inv[d - i];
            if ((d ^ i) & 1) g[i] = -g[i];
        }

        vector<mint> temp(inv.begin(), inv.begin() + 4*d + 2);
        auto h = convolve(g, temp);

        for (ll i = 0; i <= d; ++i) h[i] = f[i];
        for (ll i = d + 1; i < 4*d + 2; ++i) h[i] *= fact[i] * fact_inv[i - d - 1];

        for (ll i = 0; i <= 2*d; ++i) f[i] = h[2*i] * h[2*i + 1];
    }

    mint ans(1);
    ll i = 0;
    for (; (i + 1)*D <= N; ++i) ans *= f[i];
    for (i = i*D + 1; i <= N; ++i) ans *= i;
    cout << ans.val;

    return 0;
}
