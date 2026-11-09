/*
 * ICPC, Regionals, Europe, Benelux Algorithm Programming Contest, BAPC 2005
 * E. North-Western Winds
 * QOJ 19199
 *
 * sweep line, segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    struct point { int x, y; };

    int tc; cin >> tc;
    while (tc--) {
        int n; cin >> n;
        vector<point> p(n);
        for (auto& [x, y] : p) cin >> x >> y;
        sort(p.begin(), p.end(), [](point a, point b) {
            return a.x != b.x ? a.x < b.x : a.y > b.y;
        });
        {
            vector<int> sy;
            for (auto [x, y] : p) sy.push_back(y);
            sort(sy.begin(), sy.end());
            for (auto& [_, y] : p) y = lower_bound(sy.begin(), sy.end(), y) - sy.begin();
        }

        segment_tree<int, plus{}, integral_constant<int, 0>{}> segt(n);

        ll ans = 0;
        for (auto [x, y] : p) {
            ans += segt.prod(y, n);
            segt.set(y, segt.get(y) + 1);
        }
        cout << ans << '\n';
    }

    return 0;
}
