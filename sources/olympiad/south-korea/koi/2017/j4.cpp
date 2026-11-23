/*
 * 한국정보올림피아드, KOI 2017, 중등부 4. 산만한 고양이
 * BOJ 14866
 *
 * DFS tree
 * Date: 2026.11.23
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    const int K = m - n + 1;
    vector<vector<int>> adj(n+1);
    while (m--) {
        int x, y; cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<int> ord(n+1, -1), low(n+1);
    int clk = 0;
    ll ans = 0;

    auto dfs = [&](auto self, int px, int x) -> void {
        ord[x] = low[x] = clk++;
        int sep = px ? 1 : 0;
        for (int y : adj[x]) if (y != px) {
            if (ord[y] != -1) {
                low[x] = min(low[x], ord[y]);
            } else {
                self(self, x, y);
                low[x] = min(low[x], low[y]);
                if (low[y] >= ord[x]) ++sep;
            }
        }
        int deg = adj[x].size();
        if (deg - sep == K) ans += x;
    };
    dfs(dfs, 0, 1);

    cout << ans;
    return 0;
}
