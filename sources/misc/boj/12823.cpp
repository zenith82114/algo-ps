/*
 * Visegrad Programming Contests Preparation Camp (VPCPC) 2014
 * 41. Critical Projects
 * BOJ 12823
 *
 * topological sorting
 * Date: 2026.3.23
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<vector<int>> gph(n+1);
    vector<int> indeg(n+1);
    while (m--) {
        int x, y; cin >> x >> y;
        gph[x].push_back(y);
        ++indeg[y];
    }

    vector<int> ts, layer(n+1, 0);
    queue<int> q;
    for (int x = 1; x <= n; ++x) if (!indeg[x]) q.push(x);
    while (!q.empty()) {
        int x = q.front(); q.pop();
        ts.push_back(x);
        for (int y : gph[x]) {
            layer[y] = max(layer[y], layer[x] + 1);
            if (--indeg[y] == 0) q.push(y);
        }
    }

    vector<int> f(n+1, n);
    for (int x : views::reverse(ts)) {
        for (int y : gph[x]) f[x] = min(f[x], layer[y]);
    }

    int g = 0;
    vector<int> ans;
    for (int l = 0, r = 0; l < n; l = r) {
        r = l+1;
        while (r < n && layer[ts[l]] == layer[ts[r]]) ++r;
        if (l+1 == r && g <= layer[ts[l]]) ans.push_back(ts[l]);
        for (int i = l; i < r; ++i) g = max(g, f[ts[i]]);
    }

    cout << ans.size() << '\n';
    if (!ans.empty()) {
        sort(ans.begin(), ans.end());
        for (int x : ans) cout << x << ' ';
    }
    return 0;
}
