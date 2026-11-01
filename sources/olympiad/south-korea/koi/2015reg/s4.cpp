/*
 * 한국정보올림피아드, KOI 2015 지역대회, 고등부 4. 공중도시
 * QOJ 23228
 *
 * bridges, greedy
 * Date: 2026.11.1
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;

vector<pair<int, int> > edges;
vector<pair<int, int> > graph[100'001];
int dfn[100'001] {}, low[100'001] {};
bool is_bridge[200'000] {};

vector<int> tree[100'001];
vector<int> leaves;

void dfs_graph(int pid, int x) {
    static int clk = 0;

    dfn[x] = low[x] = ++clk;
    for (const auto& [y, id] : graph[x]) if (id != pid) {
        if (!dfn[y]) {
            dfs_graph(id, y);
            low[x] = min(low[x], low[y]);
            if (dfn[x] < low[y]) is_bridge[id] = true;
        } else {
            low[x] = min(low[x], dfn[y]);
        }
    }
}

void dfs_tree(int px, int x) {
    if (tree[x].size() == 1u) leaves.emplace_back(x);
    for (int y : tree[x]) if (y != px) dfs_tree(x, y);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    for (int id = 0; id < m; ++id) {
        int x, y; cin >> x >> y;
        edges.emplace_back(x, y);
        graph[x].emplace_back(y, id);
        graph[y].emplace_back(x, id);
    }

    union_find dsu(n+1);
    dfs_graph(-1, 1);
    for (int id = 0; id < m; ++id) if (!is_bridge[id]) {
        const auto& [x, y] = edges[id];
        dsu.merge(x, y);
    }
    for (auto [x, y] : edges) {
        x = dsu.root(x), y = dsu.root(y);
        if (x == y) continue;
        tree[x].emplace_back(y);
        tree[y].emplace_back(x);
    }
    dfs_tree(0, dsu.root(1));

    int k = leaves.size();
    cout << (k+1)/2;
    for (int i = 0; i < k/2; ++i) {
        cout << '\n' << leaves[i] << ' ' << leaves[i + k/2];
    }
    if (k&1) {
        cout << '\n' << leaves.front() << ' ' << leaves.back();
    }
    return 0;
}
