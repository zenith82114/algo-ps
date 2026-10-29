/*
 * Petrozavodsk Programming Camp, Summer 2016, Day 8: DPRK Contest
 * I. Intersection is Not Allowed!
 * QOJ 12929
 *
 * LGV lemma
 * Date: 2026.10.30
 */

#include<bits/stdc++.h>
#include"library/linear_algebra.hpp"
#include"library/modint.hpp"
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
using mint = modint<(int)1e9+7>;

constexpr int MAXN = 1e5, MAXK = 100;

mint fact[2*MAXN];
int a[MAXK], b[MAXK];

mint binom(int n, int r) {
    return fact[n] / (fact[r] * fact[n - r]);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    fact[0] = 1;
    for (int i = 1; i < 2*MAXN; ++i) fact[i] = fact[i-1] * i;

    int tc; cin >> tc;
    while (tc--) {
        int n, k; cin >> n >> k;
        for (int i = 0; i < k; ++i) cin >> a[i];
        for (int i = 0; i < k; ++i) cin >> b[i];

        matrix<mint> M(k, k);
        for (int i = 0; i < k; ++i)
        for (int j = 0; j < k; ++j) {
            M[i][j] = (b[j] < a[i] ? 0 : binom(n-1 + b[j] - a[i], n-1));
        }
        cout << mat_det(M) << '\n';
    }

    return 0;
}
