/*
 * 제4회 kriiicon
 * 5. 목공
 * BOJ 13178
 *
 * Bostan-Mori
 * Date: 2024.4.10
 */

#include<bits/stdc++.h>
#include"library/linear_recurrence.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<1092616193>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; ll m; cin >> n >> m;
    vector<mint> p(n);
    mint sump(0);
    for (auto& x : p) cin >> x, sump += x;
    for (auto& x : p) x /= sump;

    vector<mint> a(n+1, 0), c(n+2);
    a[n] = 1;
    c[0] = 1;
    c[1] = -p[n-1] - 1;
    for (int i = 2; i <= n; ++i) c[i] = p[n-i+1] - p[n-i];
    c[n+1] = p[0];

    cout << kth_of_linear_recurrence(a, c, m);
    return 0;
}
