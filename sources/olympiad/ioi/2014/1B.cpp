/*
 * International Olympiad in Informatics, IOI 2014, Day 1
 * B. Wall
 * JUNGOL 4680
 *
 * lazy segment tree
 * Date: 2026.11.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;
constexpr int INF = 1e9;

int Map(ii f, int x) {
    return clamp(x, f.first, f.second);
}
ii Compose(ii f, ii g) {
    return {Map(f, g.first), Map(f, g.second)};
}
ii Id() { return {-INF, INF}; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    dual_segment_tree<int, ii, Map, Compose, Id> segt(n, 0);
    while (m--) {
        int op, i, j, h; cin >> op >> i >> j >> h;
        segt.apply(i, j+1, (op&1) ? ii(h, INF) : ii(-INF, h));
    }
    for (int i = 0; i < n; ++i) cout << segt.get(i) << '\n';
    return 0;
}
