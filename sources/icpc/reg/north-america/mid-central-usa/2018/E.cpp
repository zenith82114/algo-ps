/*
 * ICPC, Regionals, North America, 2018 Mid-Central USA Regional Programming Contest
 * E. Coprime Integers
 * JUNGOL 22976
 *
 * Mobius inversion
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    auto Mu = mobius_function(int(1e7));
    partial_sum(Mu.begin(), Mu.end(), Mu.begin());

    auto solve = [&](int n, int m) -> ll {
        if (!n || !m) return 0;

        ll ans = 0;
        for (int i = 1, j = 0; i <= min(n, m); i = j+1) {
            j = min(n / (n / i), m / (m / i));
            ans += 1ll * (n / i) * (m / i) * (Mu[j] - Mu[i-1]);
        }
        return ans;
    };

    int a, b, c, d; cin >> a >> b >> c >> d;
    cout << (solve(b, d) - solve(a-1, d) - solve(b, c-1) + solve(a-1, c-1));
    return 0;
}
