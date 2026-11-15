/*
 * USA Computing Olympiad, USACO 2019 US Open Contest, Silver
 * 2. Cow Steeplechase II
 * QOJ 20936
 *
 * Shamos-Hoey alg.
 * Date: 2026.11.15
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;

using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    vector<pair<point, point>> segm(N);
    for (auto& s : segm) cin >> s.first >> s.second;
    // distinct endpoints guaranteed; closed checks
    auto [i, j] = intersects(segm);
    if (i > j) swap(i, j);

    int cnt = 0;
    for (int k = 0; k < N; ++k) {
        if (k != j && intersects(segm[k].first, segm[k].second,
                                    segm[j].first, segm[j].second)) {
            if (++cnt > 1) { cout << j+1; return 0; }
        }
    }
    cout << i+1;
    return 0;
}
