/*
 * RNG
 * BOJ 13725
 *
 * Bostan-Mori
 * Date: 2022.12.18
 */

#include<bits/stdc++.h>
#include"library/linear_recurrence.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<104857601>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int k; ll n; cin >> k >> n; --n;
    vector<mint> a(k), c(k+1);
    for (int i = 0; i < k; ++i) cin >> a[i];
    c[0] = 1;
    for (int i = 1; i <= k; ++i) { cin >> c[i]; c[i] = -c[i]; }
    cout << kth_of_linear_recurrence(a, c, n);
    return 0;
}
