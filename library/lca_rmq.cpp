#include<bits/stdc++.h>
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct tree {
    int n;
    vector<vector<int>> chd;
    vector<int> ord;
    static_rmq<ii> rmq;

    // par[x] is the parent of x for x >= 1; root is 0.
    tree(const vector<int>& par)
        : n(par.size()), chd(n), ord(n), rmq(build(par)) {}

    vector<ii> build(const vector<int>& par) {
        for (int x = 1; x < n; ++x) chd[par[x]].push_back(x);
        vector<ii> et;
        euler_tour(0, 0, et);
        return et;
    }

    void euler_tour(int x, int dep, vector<ii>& et) {
        ord[x] = et.size();
        et.emplace_back(dep, x);
        for (int y : chd[x]) {
            euler_tour(y, dep+1, et);
            et.emplace_back(dep, x);
        }
    }

    int lca(int x, int y) {
        int l = ord[x], r = ord[y];
        if (l > r) swap(l, r);
        return rmq.get_min(l, r).second;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> par(n);
    for (int x = 1; x < n; ++x) cin >> par[x];
    tree tr(par);

    while (q--) {
        int x, y; cin >> x >> y;
        cout << tr.lca(x, y) << '\n';
    }

    return 0;
}
