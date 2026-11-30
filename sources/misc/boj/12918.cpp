/*
 * 정리정돈
 * BOJ 12918
 *
 * min cost flow
 * Date: 2023.6.6
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
#include"library/graph_flow.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(3);

    int n; cin >> n;
    vector<vec2<int>> p(n); for (auto& a : p) cin >> a;

    int s = 2*n, t = s+1;
    min_cost_flow<int, double> mcf(2*n + 2);

    for (int i = 0; i < n; ++i) {
        mcf.add_edge(s, i, 1, 0.);
        mcf.add_edge(n+i, t, 1, 0.);
        for (int j = 0; j < n; ++j) {
            auto q(p[j]); q.x = -q.x;
            mcf.add_edge(i, n+j, 1, l2dist(p[i], q)/2);
        }
    }
    cout << mcf.flow_max(s, t).second;

    return 0;
}
