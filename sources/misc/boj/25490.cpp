/*
 * 2022 ICPC Sinchon Summer Algorithm Camp Contest
 * 중급 D. 수열의 점수
 * BOJ 25490
 *
 * DnC, two pointers
 * Date: 2026.3.16
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using mint = modint<int(1e9)+7>;
constexpr int MAXN = 2e5;

array<int, MAXN> a, rmn, rmx;
array<mint, MAXN> smn, smx, smnmx;

mint dnc(int l, int r) {
    if (l+1 == r) return (ll)a[l]*a[l];
    int m = (l + r)/2;
    mint ans = dnc(l, m) + dnc(m, r);

    rmn[m-1] = 1e9, rmx[m-1] = 0;
    smn[m] = smx[m] = smnmx[m] = 0;
    for (int j = m; j < r; ++j) {
        rmn[j] = min(rmn[j-1], a[j]);
        rmx[j] = max(rmx[j-1], a[j]);
        smn[j+1] = smn[j] + rmn[j];
        smx[j+1] = smx[j] + rmx[j];
        smnmx[j+1] = smnmx[j] + (ll)rmn[j]*rmx[j];
    }

    int lmn = 1e9, lmx = 0;
    int p = m, q = m;
    for (int i = m-1; i >= l; --i) {
        lmn = min(lmn, a[i]);
        lmx = max(lmx, a[i]);
        while (p < r && rmn[p] >= lmn) ++p;
        while (q < r && rmx[q] <= lmx) ++q;
        if (p <= q) {
            ans += mint(p - m)*lmn*lmx;
            ans += (smn[q] - smn[p])*lmx;
            ans += smnmx[r] - smnmx[q];
        } else {
            ans += mint(q - m)*lmn*lmx;
            ans += lmn*(smx[p] - smx[q]);
            ans += smnmx[r] - smnmx[p];
        }
    }
    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 0; i < n; ++i) cin >> a[i];
    cout << dnc(0, n);
    return 0;
}
