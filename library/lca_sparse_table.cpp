#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct tree {
    int n, lgn;
    vector<int> dep;
    vector<vector<int>> spt;

    void get_dep(int x, const vector<int>& par) {
        if (dep[x] != -1) return;
        get_dep(par[x], par);
        dep[x] = dep[par[x]] + 1;
    }

    // Assumes root 0, and par[0] = 0.
    tree(const vector<int>& par) : n(par.size()), dep(n, -1) {
        dep[0] = 0;
        for (int x = 1; x < n; ++x) get_dep(x, par);

        lgn = 0; while ((1<<lgn) < n) ++lgn;

        spt.resize(lgn, vector<int>(n));
        spt[0] = par;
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
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> p(n); for (int x = 1; x < n; ++x) cin >> p[x];
    tree tr(p);

    while (q--) {
        int x, y; cin >> x >> y;
        cout << tr.lca(x, y) << '\n';
    }

    return 0;
}
