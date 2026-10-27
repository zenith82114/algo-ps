#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct graph {
    int n;
    vector<vector<ii>> adj;
    vector<ii> edges;
    vector<char> status;   // visited? (0/1)
    vector<int> pred;

    graph(int n) : n(n), adj(n), status(n), pred(n) {}

    void add_edge(int x, int y) {
        adj[x].emplace_back(edges.size(), y);
        adj[y].emplace_back(edges.size(), x);
        edges.emplace_back(x, y);
    }

    ii dfs(int px, int x) {
        status[x] = 1;

        for (const auto& [i, y] : adj[x]) if (y != px) {
            if (!status[y]) {
                pred[y] = i;
                ii r = dfs(x, y);
                if (r.first != -1) return r;
            }
            else return ii(i, x);
        }
        return ii(-1, -1);
    }

    pair<vector<int>, vector<int>> find_cycle() {
        fill(begin(status), end(status), 0);

        ii r(-1, -1);
        for (int x = 0; x < n; ++x) {
            if (!status[x] && (r = dfs(-1, x)).first != -1) break;
        }
        auto [i, e] = r;
        if (i == -1) return {};

        vector<int> cycle_v, cycle_e;
        int s = edges[i].first ^ edges[i].second ^ e;

        for (int x = e; x != s;) {
            cycle_v.push_back(x);
            int j = pred[x];
            cycle_e.push_back(j);
            x = edges[j].first ^ edges[j].second ^ x;
        }
        cycle_v.push_back(s);
        cycle_e.push_back(i);
        return {cycle_v, cycle_e};
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    graph gph(n);
    while (m--) {
        int x, y; cin >> x >> y;
        gph.add_edge(x, y);
    }

    auto [cycle_v, cycle_e] = gph.find_cycle();
    if (cycle_v.empty()) cout << "-1\n";
    else {
        cout << cycle_v.size() << '\n';
        for (int x : cycle_v) cout << x << ' ';
        cout << '\n';
        for (int i : cycle_e) cout << i << ' ';
        cout << '\n';
    }

    return 0;
}
