/*
 * North American Invitational Programming Contest, NAIPC 2019
 * D. It's a Mod, Mod, Mod, Mod World
 * BOJ 16998
 *
 * floor sum of arithmetic progression
 * Date: 2026.10.31
 */

#include<iostream>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int q; cin >> q;
    while (q--) {
        ll p, q, n; cin >> p >> q >> n;
        ll res = floor_linear_sum(n, q, p, p);
        cout << n*(n+1)/2*p - res*q << '\n';
    }
    return 0;
}
