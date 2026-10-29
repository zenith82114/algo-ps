/*
 * Russia Open Olympiad in Informatics 2021/2022 Day 1
 * A. Good arrays
 * QOJ 16267
 *
 * DP, combinatorics
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using mint = modint<998244353>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, c; cin >> n >> c;

    auto spf = prime_sieve(c).first;
    vector<mint> nH(32);
    nH[0] = 1;
    for (int k = 1; k < 32; ++k) nH[k] = nH[k - 1] * (n + k - 1) / k;

    mint ans(1);
    vector<mint> f(c+1);
    f[1] = 1;
    for (int x = 2; x <= c; ++x) {
        int p = spf[x];
        int q = 1, k = 0;
        while (x % (p*q) == 0) q *= p, ++k;
        ans += (f[x] = f[x/q] * nH[k]);
    }
    cout << ans;
    return 0;
}
