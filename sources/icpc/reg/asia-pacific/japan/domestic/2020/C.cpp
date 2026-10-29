/*
 * ICPC, Regionals, Asia Pacific, Japan, 2020 Japan Domestic Contest
 * C. Luggage
 * JUNGOL 13435
 *
 * integer factorization, binary search
 * Date: 2026.10.30
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    ll n;
    for (cin >> n; n; cin >> n) {
        vector<ll> div = get_divisors(n);
        int m = div.size();
        ll ans = n + 2;

        for (int i = 0; i < m; ++i) {
            ll q = div[i];
            int r0 = min(i, m - i + 1);

            int l = 0, r = r0 + 1;
            while (l+1 < r) {
                int mid = (l + r)>>1;
                ll x = div[mid];
                if (x*x >= q) r = mid;
                else l = mid;
                (x*x < q ? l : r) = mid;
            }

            while (l >= 0 && q % div[l]) --l;
            if (l >= 0) ans = min(ans, div[l] + q/div[l] + n/q);
            while (r <= r0 && q % div[r]) ++r;
            if (r <= r0) ans = min(ans, div[r] + q/div[r] + n/q);
        }

        cout << ans << '\n';
    }

    return 0;
}
