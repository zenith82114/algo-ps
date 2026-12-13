/*
 * ICPC, World Finals, ACM-ICPC World Finals 2015
 * C. Catering
 * BOJ 10786
 *
 * min cost flow
 * Date: 2026.12.13
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    const int s = 2*n + 1, t = s+1;
    min_cost_flow<int, int> mcf(t+1);
    mcf.add_edge(s, 0, k, 0);
    for (int x = 1; x < n; ++x) mcf.add_edge(s, x, 1, 0);
    for (int x = 1; x <= n; ++x) mcf.add_edge(n+x, t, 1, 0);
    for (int x = 0; x < n; ++x)
    for (int y = x+1; y <= n; ++y) {
        int w; cin >> w;
        mcf.add_edge(x, n+y, 1e9, w);
    }
    cout << mcf.flow_max(s, t).second;
    return 0;
}
