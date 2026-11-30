/*
 * 서강대학교 2021 Sogang Programming Contest, Master
 * H. 내가 몇 등이었지??
 * BOJ 23745
 *
 * half plane intersection
 * Date: 2026.11.30
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, Q; cin >> n >> m >> Q;
    vector<int> p(n+1), q(n+1), r(n+1);
    for (int i = 1; i <= n; ++i) cin >> p[i] >> q[i] >> r[i];

    vector<halfplane<int>> hp;
    hp.emplace_back(1, 0, 0);       // x > 0
    hp.emplace_back(-1, 0, 1e8);    // x < inf
    hp.emplace_back(0, 1, 0);       // y > 0
    hp.emplace_back(0, -1, 1e8);    // y < inf
    while (m--) {
        int i, j; cin >> i >> j;
        if (p[i]==p[j] && q[i]==q[j]) continue;
        hp.emplace_back(p[i]-p[j], q[i]-q[j], r[i]-r[j]);
    }
    auto hpi = halfplane_intersection(hp, true);
    m = hpi.size();
    assert(m > 0);

    while (Q--) {
        int i, j; cin >> i >> j;
        if (p[i]==p[j] && q[i]==q[j]) {
            if (r[i] > r[j]) cout << ">\n";
            if (r[i] ==r[j]) cout << "=\n";
            if (r[i] < r[j]) cout << "<\n";
            continue;
        }

        halfplane<int> e(p[i]-p[j], q[i]-q[j], r[i]-r[j]);
        vector<int> s(m);
        for (int i = 0; i < m; ++i) {
            s[i] = geometry_detail::vertex_side(hpi[i], hpi[(i+1)%m], e);
        }
        if (all_of(s.begin(), s.end(), [](int x) { return x >= 0; })) cout << ">\n";
        else
        if (all_of(s.begin(), s.end(), [](int x) { return x <= 0; })) cout << "<\n";
        else cout << "?\n";
    }

    return 0;
}
