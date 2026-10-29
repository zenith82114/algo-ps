/*
 * ICPC, Regionals, Europe, Benelux Algorithm Programming Contest, BAPC 2012 Preliminaries
 * G. Gunslinger
 * JUNGOL 22030
 *
 * convex hull
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(3);

    int tc; cin >> tc;
    while (tc--) {
        point s, t; cin >> s >> t;
        int N; cin >> N;
        vector<point> G(N);
        for (auto& p : G) cin >> p;
        auto H = convex_hull(G);

        if (inside_convex(H, s, true) || inside_convex(H, t, true)) {
            cout << "IMPOSSIBLE\n";
            continue;
        }
        if (!intersects(H, s, t)) {
            cout << l2dist(s, t) << '\n';
            continue;
        }

        H.push_back(s);
        H.push_back(t);
        {
            swap(H[0], *min_element(H.begin(), H.end()));
            sort(H.begin() + 1, H.end(), [o = H[0]](point a, point b) {
                int s = ccw(o, a, b);
                return s ? s > 0 : cmp(l2dist_squared(o, a), l2dist_squared(o, b)) < 0;
            });
            vector<point> nH;
            size_t sz = 0;
            for (auto p : H) {
                // strictly ccw < 0 here to keep s, t even if on edge
                while (sz > 1 && ccw(nH[sz - 2], nH[sz - 1], p) < 0) {
                    nH.pop_back(); --sz;
                }
                nH.push_back(p); ++sz;
            }

            H.swap(nH);
        }
        assert(find(H.begin(), H.end(), s) != H.end());
        assert(find(H.begin(), H.end(), t) != H.end());

        int M = H.size();
        auto nxt = [M](int i) { return i+1 == M ? 0 : i+1; };

        double d1 = 0.;
        int i = find(H.begin(), H.end(), s) - H.begin();
        for (; H[i] != t; i = nxt(i)) d1 += l2dist(H[i], H[nxt(i)]);

        double d2 = 0.;
        i = find(H.begin(), H.end(), t) - H.begin();
        for (; H[i] != s; i = nxt(i)) d2 += l2dist(H[i], H[nxt(i)]);

        cout << min(d1, d2) << '\n';
    }

    return 0;
}
