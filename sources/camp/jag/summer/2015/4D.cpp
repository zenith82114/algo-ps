/*
 * ICPC Japanese Alumni Group, JAG Summer Camp 2015 Day 4
 * D. Identity Function
 * Open Cup 2015/2016 Stage 2: Grand Prix of Japan
 * D. Identity Function
 * QOJ 3051
 *
 * Euler's totient function
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    auto v = factorize(n);
    for (size_t i = 1; i < v.size(); ++i) {
        if (v[i-1] == v[i]) { cout << -1; return 0; }
    }

    ll ans = 1;
    for (int p : v) {
        if (gcd(n, p-1) != 1) { cout << -1; return 0; }

        auto div = get_divisors(phi_naive(p-1));
        for (int d : div) if (pow_mod(n, d, p-1) == 1) {
            ans = lcm(ans, d); break;
        }
    }

    cout << ans;
    return 0;
}
