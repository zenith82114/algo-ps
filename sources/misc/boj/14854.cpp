/*
 * 이항 계수 6
 * BOJ 14854
 *
 * Lucas's theorem, Chinese remainder theorem
 * Date: 2024.2.26
 */

#include<bits/stdc++.h>
#include"library/combinatorics.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    binomial_mod binom(142857);

    int tc; cin >> tc;
    while (tc--) {
        int n, k; cin >> n >> k;
        cout << binom(n, k) << '\n';
    }
    return 0;
}
