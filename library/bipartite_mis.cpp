#include<bits/stdc++.h>
#include"library/bipartite_matching.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int nL, nR, m; cin >> nL >> nR >> m;
    bipartite_matching bm(nL, nR);
    while (m--) {
        int x, y; cin >> x >> y;
        bm.add_edge(x, y);
    }
    bm.max_matching();

    vector<char> visL(nL), visR(nR);
    queue<int> q;
    for (int x = 0; x < nL; ++x) if (bm.mateL[x] == -1) {
        visL[x] = 1;
        q.push(x);
    }
    while (!q.empty()) {
        int x = q.front(); q.pop();
        for (int y : bm.adj[x]) {
            if (!visR[y] && bm.mateR[y] != x) {
                visR[y] = 1;
                int nx = bm.mateR[y];
                visL[nx] = 1;
                q.push(nx);
            }
        }
    }

    vector<int> mis;
    for (int x = 0; x < nL; ++x) if (visL[x]) mis.push_back(x);
    for (int y = 0; y < nR; ++y) if (!visR[y]) mis.push_back(nL + y);
    cout << mis.size() << '\n';
    for (int v : mis) cout << v << ' ';
    return 0;
}
