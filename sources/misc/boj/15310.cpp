/*
 * 경기과학고등학교 나는코더다 2017 송년대회
 * F. 아티스트
 * BOJ 15310
 *
 * convex hull, DnC
 * Date: 2026.12.1
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct point { ll X = 0, Y = 0; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    vector<int> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];

    vector<int> ids(n); iota(ids.begin(), ids.end(), 0);
    vector<ll> cost(n);

    auto oracle = [&](ll a, ll b) {
        for (int i = 0; i < n; ++i) cost[i] = a*x[i] + b*y[i];

        nth_element(ids.begin(), ids.begin()+k, ids.end(),
            [&](int i, int j) { return cost[i] < cost[j]; }
        );

        point p;
        for (int u = 0; u < k; ++u) {
            p.X += x[ids[u]];
            p.Y += y[ids[u]];
        }
        return p;
    };

    point L = oracle(1, 0);
    point R = oracle(0, 1);
    ll ans = min(L.X * L.Y, R.X * R.Y);

    auto dnc = [&](auto&& self, point l, point r) -> void {
        ll a = l.Y - r.Y;
        ll b = r.X - l.X;
        if (a <= 0 || b <= 0) return;

        point m = oracle(a, b);
        if (a*m.X + b*m.Y == a*l.X + b*l.Y) return;
        ans = min(ans, m.X * m.Y);
        self(self, l, m);
        self(self, m, r);
    };
    dnc(dnc, L, R);
    cout << ans;
    return 0;
}
