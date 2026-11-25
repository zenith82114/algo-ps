/*
 * 한국정보올림피아드, KOI 2015, 중등부 4. 미술관
 * BOJ 10839
 *
 * convex hull
 * Date: 2025.9.16
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> p(n); for (auto& a : p) cin >> a;
    p.push_back(p[0]);

    auto hull = [&](int l, int r) {
        int sz = 0;
        vector<int> h;
        for (int i = l; i <= r; ++i) {
            while (sz >= 2 && ccw(p[h[sz-2]], p[h[sz-1]], p[i]) >= 0) {
                --sz; h.pop_back();
            }
            ++sz; h.push_back(i);
        }
        return h;
    };

    int s, e; cin >> s >> e;
    vector<int> h;
    if (min(s, e) == 0) {
        h = hull(max(s, e), n);
        h.back() = 0;
    }
    else h = hull(min(s, e), max(s, e));
    if (h[0] == e) reverse(h.begin(), h.end());

    cout << h.size() << '\n';
    for (int i : h) cout << i << ' ';
    return 0;
}
