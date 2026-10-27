#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct tree {
    int n, lgn;
    vector<vector<int>> adj;
    vector<int> dep;
    vector<vector<int>> spt;

    tree(int n) : n(n), adj(n), dep(n, 0) {
        lgn = 0; while ((1<<lgn) < n) ++lgn;
        spt.resize(lgn, vector<int>(n));
    }

    void add_edge(int x, int y) {
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    void dfs(int px, int x) {
        spt[0][x] = px;
        for (int y : adj[x]) if (y != px) {
            dep[y] = dep[x] + 1;
            dfs(x, y);
        }
    }

    void preprocess() {
        dfs(0, 0);

        for (int i = 1; i < lgn; ++i)
        for (int x = 0; x < n; ++x) {
            spt[i][x] = spt[i-1][spt[i-1][x]];
        }
    }

    int lca(int x, int y) {
        if (dep[x] < dep[y]) swap(x, y);
        int h = dep[x] - dep[y];
        for (int i = lgn-1; i >= 0; --i) {
            if ((h>>i) & 1) x = spt[i][x];
        }
        if (x == y) return x;

        for (int i = lgn-1; i >= 0; --i) {
            if (spt[i][x] != spt[i][y]) x = spt[i][x], y = spt[i][y];
        }
        return spt[0][x];
    }

    int kth_on_path(int x, int y, int k) { // 0-index k
        int w = lca(x, y);
        int a = dep[x] - dep[w], b = dep[y] - dep[w];
        if (k > a+b) return -1;

        if (k < a) {
            for (int i = lgn-1; i >= 0; --i) {
                if ((k>>i) & 1) x = spt[i][x];
            }
            return x;
        }
        else {
            k = a+b - k;
            for (int i = lgn-1; i >= 0; --i) {
                if ((k>>i) & 1) y = spt[i][y];
            }
            return y;
        }
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    tree tr(n);
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        tr.add_edge(x, y);
    }
    tr.preprocess();

    while (q--) {
        int x, y, k; cin >> x >> y >> k;
        cout << tr.kth_on_path(x, y, k) << '\n';
    }

    return 0;
}
