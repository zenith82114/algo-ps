/*
 * ICPC, Regionals, Europe, Northwestern Europe Regional Contest, NWERC 2012
 * A. Admiral
 * QOJ 3564
 *
 * min cost flow
 * Date: 2026.11.6
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    while (cin.peek() != EOF) {
        int V, E; cin >> V >> E;
        min_cost_flow<int, int> mcf(2*V);
        mcf.add_edge(1, V + 1, 2, 0);
        for (int i = 2; i < V; ++i) {
            mcf.add_edge(i, V + i, 1, 0);
        }
        while (E--) {
            int x, y, w; cin >> x >> y >> w;
            if (x != V) mcf.add_edge(V + x, y, 1, w);
        }
        cout << mcf.flow_max(1, V).second << '\n';
        cin >> std::ws;
    }

    return 0;
}
