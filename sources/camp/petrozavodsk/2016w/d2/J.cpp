/*
 * Petrozavodsk Programming Camp, Winter 2016, Day 2: Japanese Contest - Asian GP Warm-Up
 * J. Longest Shortest Path
 * ICPC Japanese Alumni Group, JAG Practice Contest for ACM-ICPC Asia Regional 2015
 * J. Longest Shortest Path
 * QOJ 171
 *
 * LP dual, min cost flow
 * Date: 2026.11.6
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M, P, s, t; cin >> N >> M >> P >> s >> t;
    min_cost_flow<int, int> mcf(N+1);
    while (M--) {
        int x, y, d, c; cin >> x >> y >> d >> c;
        mcf.add_edge(x, y, c, d);
    }

    double ans = std::numeric_limits<double>::max();
    for (auto [F, C] : mcf.plot(s, t)) ans = min(ans, double(C + P)/F);

    cout << fixed << setprecision(9) << ans;
    return 0;
}
