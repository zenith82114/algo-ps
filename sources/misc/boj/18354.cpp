/*
 * 다항식과 쿼리 2
 * BOJ 18354
 *
 * Chirp Z transform
 * Date: 2026.11.22
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/polynomial.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

constexpr int MOD = 1030307;
using mint = modint<MOD>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<mint> f(n+1); for (auto& x : f) cin >> x;

    constexpr mint w(2);
    vector<int> dlog(MOD);
    mint x(1);
    for (int i = 0; i < MOD-1; ++i) {
        dlog[x.val] = i;
        x *= w;
    }

    auto g = chirp_z_transform(f, w, MOD);

    int k; cin >> k;
    while (k--) {
        int x; cin >> x;
        cout << (x ? g[dlog[x]] : f[0]) << '\n';
    }

    return 0;
}
