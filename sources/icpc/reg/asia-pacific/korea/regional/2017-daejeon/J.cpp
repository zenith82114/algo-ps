/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Daejeon 2017
 * J. Strongly Matchable
 * QOJ 13116
 *
 * graph theory, maximum flow
 * Date: 2026.11.6
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ii = pair<int, int>;
const int INF = 1e9;

bool adj[100][100] {};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    max_flow<int> mf(2*n);

    for (int x = 0; x < n; ++x) mf.add_edge(2*x, 2*x+1, 1);
    while (m--) {
        int x, y; cin >> x >> y; --x; --y;
        adj[x][y] = adj[y][x] = true;
        mf.add_edge(2*x+1, 2*y, INF);
        mf.add_edge(2*y+1, 2*x, INF);
    }

    for (int x = 0; x < n; ++x)
    for (int y = x+1; y < n; ++y) if (!adj[x][y]) {
        for (size_t i = 0; i < mf.cap.size(); i += 2) {
            mf.cap[i] += mf.cap[i+1];
            mf.cap[i+1] = 0;
        }
        if (mf.flow(2*x+1, 2*y) < n/2) { cout << -1; return 0; }
    }
    cout << 1; return 0;
}
