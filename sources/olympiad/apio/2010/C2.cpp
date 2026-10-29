/*
 * Asia-Pacific Informatics Olympiad, APIO 2010
 * C. Signaling
 * QOJ 393
 *
 * Bulldozer trick
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

struct orient {
    vec2<int> v;
    int i, j;

    orient(int i, int j, point a, point b) : v(b - a), i(i), j(j) {}

    bool operator<(const orient& o) const {
        int c = ccw(v, o.v);
        return c ? c > 0 : ii(i, j) < ii(o.i, o.j);
    }
    bool operator==(const orient& o) const {
        return ccw(v, o.v) == 0;
    }
};

ll ch3(ll n) { return n*(n-1)*(n-2)/6; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> p(n);
    for (auto& pi : p) cin >> pi;
    sort(begin(p), end(p));

    vector<orient> v;
    for (int i = 0; i < n; ++i)
    for (int j = i+1; j < n; ++j) v.emplace_back(i, j, p[i], p[j]);
    sort(begin(v), end(v));

    vector<int> loc(n); iota(begin(loc), end(loc), 0);

    ll cnt = 0;
    for (const auto& [_, i, j] : v) {
        int k = min(loc[i], loc[j]);
        cnt += k*(n - k - 2);
        swap(loc[i], loc[j]);
        swap(p[loc[i]], p[loc[j]]);
    }

    double ans = n - (double)cnt/ch3(n);
    cout << ans;
    return 0;
}
