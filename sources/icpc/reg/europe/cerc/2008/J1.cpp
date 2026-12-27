/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CERC 2008
 * J. In case of failure
 * BOJ 7890
 *
 * sweep, segment tree
 * Date: 2026.12.27
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

void compress(vector<int>& v) {
    vector<int> sv(v);
    sort(sv.begin(), sv.end());
    for (int& x : v) x = lower_bound(sv.begin(), sv.end(), x) - sv.begin();
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    static vector<point> b;
    constexpr auto Op = [](int i, int j) {
        if (i == -1) return j;
        if (j == -1) return i;
        if (b[i] != b[j]) return b[i] < b[j] ? i : j;
        return min(i, j);
    };

    int tc; cin >> tc;
    while (tc--) {
        int n; cin >> n;
        vector<point> a(n); for (auto& p : a) cin >> p;

        b.resize(n);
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
            compress(v);

            vector<int> ord(n); iota(ord.begin(), ord.end(), 0);
            sort(ord.begin(), ord.end(), [&](int i, int j) {
                if (u[i] != u[j]) return u[i] > u[j];
                return v[i] > v[j];
            });

            segment_tree<int, Op, integral_constant<int, -1>{}> segt(n);

            for (int i : ord) {
                int j = segt.prod(v[i], n);
                if (j != -1) {
                    ll sd = l2dist_squared(a[i], a[j]);
                    ans[i] = min(ans[i], sd);
                    ans[j] = min(ans[j], sd);
                }
                segt.set(v[i], Op(i, segt.get(v[i])));
            }
        }

        for (int i = 0; i < n; ++i) cout << ans[i] << '\n';
    }

    return 0;
}
