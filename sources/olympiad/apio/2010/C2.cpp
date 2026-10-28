/*
 * Asia-Pacific Informatics Olympiad, APIO 2010
 * C. Signaling
 * QOJ 393
 *
 * Bulldozer trick
 * Date: 2026.9.28
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

struct vec2 {
    i64 dx, dy;
    int i, j;

    vec2(int i, int j, const ii& a, const ii& b)
    : dx(b.first - a.first), dy(b.second - a.second), i(i), j(j) {}

    bool operator<(const vec2& oth) const {
        i64 cx = dy*oth.dx - dx*oth.dy;
        return cx ? cx < 0 : ii(i, j) < ii(oth.i, oth.j);
    }
    bool operator==(const vec2& oth) const {
        return dy*oth.dx == dx*oth.dy;
    }
};

i64 ch3(i64 n) { return n*(n-1)*(n-2)/6; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<ii> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    sort(begin(p), end(p));

    vector<vec2> v;
    for (int i = 0; i < n; ++i)
    for (int j = i+1; j < n; ++j) v.emplace_back(i, j, p[i], p[j]);
    sort(begin(v), end(v));

    vector<int> loc(n); iota(begin(loc), end(loc), 0);

    i64 cnt = 0;
    for (const auto& [dx, dy, i, j] : v) {
        int k = min(loc[i], loc[j]);
        cnt += k*(n - k - 2);
        swap(loc[i], loc[j]);
        swap(p[loc[i]], p[loc[j]]);
    }

    double ans = n - (double)cnt/ch3(n);
    cout << ans;
    return 0;
}
