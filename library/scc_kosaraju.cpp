#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct scc_graph {
    int n;
    vector<vector<int>> adj, adj_rev;
    vector<char> vis;
    vector<vector<int>> sccs;

    scc_graph(int n)
    : n(n), adj(n), adj_rev(n), vis(n, 0) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
        adj_rev[y].push_back(x);
    }

    void dfs(int x, vector<int>& ord) {
        vis[x] = 1;
        for (int y : adj[x]) if (vis[y] == 0) dfs(y, ord);
        ord.push_back(x);
    }

    void dfs_rev(int x, vector<int>& scc) {
        vis[x] = 0;
        scc.push_back(x);
        for (int y : adj_rev[x]) if (vis[y] == 1) dfs_rev(y, scc);
    }

    // Fills `sccs` in topological order.
    void find_sccs() {
        vector<int> ord;
        for (int x = 0; x < n; ++x) if (vis[x] == 0) dfs(x, ord);
        reverse(begin(ord), end(ord));
        for (int x : ord) if (vis[x] == 1) {
            sccs.emplace_back();
            auto& scc = sccs.back();
            dfs_rev(x, scc);
        }
        // Kosaraju's finds SCCs in topological order.
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    scc_graph gph(n);
    while (m--) {
        int x, y; cin >> x >> y;
        gph.add_edge(x, y);
    }

    gph.find_sccs();

    cout << gph.sccs.size() << '\n';
    for (const auto& scc : gph.sccs) {
        cout << scc.size();
        for (int x : scc) cout << ' ' << x;
        cout << '\n';
    }

    return 0;
}
