#include<bits/stdc++.h>
#include"library/fenwick_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct tree {
    int n;
    vector<vector<int>> chd;
    vector<ii> et;

    void dfs(int x, int& clk) {
        et[x].first = ++clk;
        for (int y : chd[x]) dfs(y, clk);
        et[x].second = clk;
    }

    tree(const vector<int>& par) : n(par.size()), chd(n), et(n) {
        for (int x = 1; x < n; ++x) chd[par[x]].push_back(x);
        int clk = -1; dfs(0, clk);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int x = 0; x < n; ++x) cin >> a[x];
    vector<int> p(n); for (int x = 1; x < n; ++x) cin >> p[x];

    tree T(p);
    fenwick_tree<ll> fw(n);
    for (int x = 0; x < n; ++x) fw.add(T.et[x].first, a[x]);
    while (q--) {
        int op; cin >> op;
        if (op == 0) {
            int x, v; cin >> x >> v;
            fw.add(T.et[x].first, v);
        }
        else {
            int x; cin >> x;
            cout << fw.sum(T.et[x].first, T.et[x].second) << '\n';
        }
    }

    return 0;
}
