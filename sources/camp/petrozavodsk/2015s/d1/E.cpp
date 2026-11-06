/*
 * Petrozavodsk Programming Camp, Summer 2015, Day 1: Japanese Contest
 * E. Cost Performance Flow
 * ICPC Japanese Alumni Group, JAG Spring Contest 2015
 * E. Cost Performance Flow
 * QOJ 130
 *
 * min cost flow
 * Date: 2026.11.6
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
#include"library/rational.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    int s, t; cin >> s >> t;
    min_cost_flow<int, int> mcf(n+1);
    while (m--) {
        int a, b, u, c; cin >> a >> b >> u >> c;
        mcf.add_edge(a, b, u, c);
    }

    vector<int> x, y;
    for (auto [xi, yi] : mcf.plot(s, t)) {
        x.push_back(xi);
        y.push_back(yi);
    }
    ll M = x.back();

    rational ans(M*M);
    for (int i = 0; i+1 < (int)x.size(); ++i) {
        ll c = (y[i+1] - y[i]) / (x[i+1] - x[i]);

        rational x_star(M - c*y[i] + c*c*x[i], 1 + c*c);
        if (x[i] < x_star && x_star < x[i+1]) {
            // squared distance from (M, 0) to the line y = y[i] + c(x - x[i])
            ll k = c*(M - x[i]) + y[i];
            ans = min(ans, rational(k*k, 1 + c*c));
            break;
        }

        ans = min<rational>(ans, y[i+1]*y[i+1] + (M - x[i+1])*(M - x[i+1]));
    }

    cout << ans << (ans.q == 1 ? "/1" : "");
    return 0;
}
