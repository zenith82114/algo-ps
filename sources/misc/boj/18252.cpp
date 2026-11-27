/*
 * Good Bye, BOJ 2019!
 * F. 별이 빛나는 밤에
 * BOJ 18252
 *
 * convex hull, two pointers
 * Date: 2025.1.4
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;

using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vector<point> h;
    {
        int n; cin >> n;
        point t, s; cin >> t >> s;
        vector<point> L {s, t}, R {s, t};
        for (int i = 0; i < n; ++i) {
            int y, xl, xr; cin >> y >> xl >> xr;
            L.emplace_back(xl, y);
            R.emplace_back(xr, y);
        }

        auto LH = convex_hull(L);
        rotate(LH.begin(), find(LH.begin(), LH.end(), s), LH.end());
        LH.erase(find(LH.begin(), LH.end(), t), LH.end());

        auto RH = convex_hull(R);
        rotate(RH.begin(), find(RH.begin(), RH.end(), t), RH.end());
        RH.erase(find(RH.begin(), RH.end(), s), RH.end());

        h.insert(h.end(), LH.begin(), LH.end());
        h.insert(h.end(), RH.begin(), RH.end());
    }
    int m = h.size();
    auto area2 = [&] (int i, int j, int k) {
        return abs(cross(h[i], h[j], h[k]));
    };

    ll ans = 0;
    for (int i = 0; i+2 < m; ++i) {
        for (int j = i+1, k = i+2; j < m; ++j) {
            while (k+1 < m && area2(i, j, k) < area2(i, j, k+1)) ++k;
            ans = max(ans, area2(i, j, k));
        }
    }
    cout << (ans/2) << '.' << ((ans&1)*5);
    return 0;
}
