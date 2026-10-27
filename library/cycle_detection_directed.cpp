#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct graph {
    int n;
    vector<vector<ii>> adj;
    vector<ii> edges;
    vector<char> status;   // unvisited(0), visiting(1), visited(2)
    vector<int> pred;

    graph(int n) : n(n), adj(n), status(n), pred(n) {}

    void add_edge(int x, int y) {
        adj[x].emplace_back(edges.size(), y);
        edges.emplace_back(x, y);
    }

    int dfs(int x) {
        status[x] = 1;

        for (const auto& [i, y] : adj[x]) {
            if (status[y] == 0) {
                pred[y] = i;
                int j = dfs(y);
                if (j != -1) return j;
            }
            else if (status[y] == 1) return i;
        }
        status[x] = 2;
        return -1;
    }

    vector<int> find_cycle() {
        fill(begin(status), end(status), 0);

        int i = -1;
        for (int x = 0; x < n; ++x) {
            if (status[x] == 0 && (i = dfs(x)) != -1) break;
        }
        if (i == -1) return {};

        vector<int> cycle {i};
        auto [e, s] = edges[i];
        for (int x = e; x != s;) {
            int j = pred[x];
            cycle.push_back(j);
            x = edges[j].first;
        }
        reverse(begin(cycle), end(cycle));
        return cycle;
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

    auto cycle = gph.find_cycle();
    if (cycle.empty()) cout << "-1\n";
    else {
        cout << cycle.size() << '\n';
        for (int i : cycle) cout << i << '\n';
    }

    return 0;
}
