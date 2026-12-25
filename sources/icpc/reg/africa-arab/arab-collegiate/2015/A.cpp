/*
 * ICPC, Regionals, Africa and Arab, 2015 Arab Collegiate Programming Contest
 * A. Christmas Tree
 * BOJ 18670
 *
 * euler tour, LCA
 * Date: 2026.12.25
 */

#include<bits/stdc++.h>
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;

vector<int> adj[MAXN];
int ord[MAXN];
vector<ii> et;

struct compare {
    bool operator()(int x, int y) const {
        return ord[x] < ord[y];
    }
};

void dfs(int px, int x, int dep) {
    ord[x] = et.size();
    et.emplace_back(dep, x);
    for (int y : adj[x]) if (y != px) {
        dfs(x, y, dep+1);
        et.emplace_back(dep, x);
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int n; cin >> n;
        for (int x = 0; x < n; ++x) adj[x].clear();
        for (int i = 1; i < n; ++i) {
            int x, y; cin >> x >> y;
            adj[x].push_back(y);
            adj[y].push_back(x);
        }
        et.clear();
        dfs(-1, 0, 0);

        static_rmq<ii> rmq(et);
        auto lca = [&](int x, int y) {
            int l = ord[x], r = ord[y];
            if (l > r) swap(l, r);
            return rmq.get(l, r).second;
        };

        set<int, compare> s;

        int q; cin >> q;
        while (q--) {
            char op; int x; cin >> op >> x;
            if (op == '+') s.emplace(x); else s.erase(x);
            if (s.empty()) cout << "-1\n";
            else cout << lca(*s.begin(), *s.rbegin()) << '\n';
        }
    }

    return 0;
}
