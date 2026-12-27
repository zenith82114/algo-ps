/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CERC 2008
 * J. In case of failure
 * BOJ 7890
 *
 * DnC
 * Date: 2026.12.27
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int n; cin >> n;
        vector<point> a(n); for (auto& p : a) cin >> p;
        vector<point> b(n);
        vector<int> u(n), v(n);
        vector<ll> ans(n, LLONG_MAX);

        for (bool sw : {false, true})
        for (int sx : {+1, -1}) for (int sy : {+1, -1}) {
            for (int i = 0; i < n; ++i) {
                auto& [x, y] = b[i];
                x = sx * (sw ? a[i].y : a[i].x);
                y = sy * (sw ? a[i].x : a[i].y);
                u[i] = x - y;
                v[i] = y;
            }

            vector<int> ord(n); iota(ord.begin(), ord.end(), 0);
            sort(ord.begin(), ord.end(), [&](int i, int j) {
                if (u[i] != u[j]) return u[i] > u[j];
                return v[i] > v[j];
            });

            vector<int> tmp(n);

            auto dnc = [&](auto&& self, int l, int r) {
                if (l+1 >= r) return;

                int m = (l + r)/2;
                self(self, l, m);
                self(self, m, r);

                int i = l, j = m, k = l;
                int best = -1;

                while (i < m || j < r) {
                    if (j == r || (i < m && v[ord[i]] >= v[ord[j]])) {
                        int z = ord[i++];
                        if (best == -1 || b[z] < b[best]) best = z;
                        tmp[k++] = z;
                    } else {
                        int z = ord[j++];
                        if (best != -1) {
                            ll sd = l2dist_squared(a[z], a[best]);
                            ans[z] = min(ans[z], sd);
                            ans[best] = min(ans[best], sd);
                        }
                        tmp[k++] = z;
                    }
                }
                for (i = l; i < r; ++i) ord[i] = tmp[i];
            };
            dnc(dnc, 0, n);
        }

        for (int i = 0; i < n; ++i) cout << ans[i] << '\n';
    }

    return 0;
}
