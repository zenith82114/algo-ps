#pragma once
#include<algorithm>
#include<numeric>
#include<vector>

// Returns `dom[x]` := the immediate dominator of `x` in the directed graph `adj` with respect to `root`,
// or `-1` if `x` is unreachable from `root`.
// `dom[root] = root`.
// O(m log n) Lengauer-Tarjan.
std::vector<int> get_dominators(const std::vector<std::vector<int>>& adj, int root) {
    int n = adj.size();
    std::vector<std::vector<int>> adj_rev(n), bucket(n);
    std::vector<int> par(n), et(n, -1), iet(n), sdom(n), dsu(n), best(n), idom(n);
    // everything except et/iet is in DFS order labels

    int clk = 0;
    auto dfs = [&](auto self, int x) -> void {
        et[x] = clk; iet[clk] = x; ++clk;
        for (int y : adj[x]) {
            if (et[y] == -1) {
                self(self, y);
                par[et[y]] = et[x];
            }
            adj_rev[et[y]].push_back(et[x]);
        }
    };
    dfs(dfs, root);

    std::iota(sdom.begin(), sdom.end(), 0);
    std::iota(dsu.begin(), dsu.end(), 0);
    std::iota(best.begin(), best.end(), 0);

    auto eval = [&](auto self, int v, int x = 0) {
        if (dsu[v] == v) return x ? -1 : v;
        int u = self(self, dsu[v], x+1);
        if (u < 0) return v;
        if (sdom[best[v]] > sdom[best[dsu[v]]]) best[v] = best[dsu[v]];
        dsu[v] = u;
        return x ? u : best[v];
    };

    for (int w = clk-1; w >= 0; --w) {
        for (int v : adj_rev[w]) {
            sdom[w] = std::min(sdom[w], sdom[eval(eval, v)]);
        }
        if (w) bucket[sdom[w]].push_back(w);

        for (int v : bucket[w]) {
            int u = eval(eval, v);
            idom[v] = sdom[u] == sdom[v] ? sdom[v] : u;
        }
        if (w) dsu[w] = par[w];
    }
    for (int w = 1; w < clk; ++w) {
        if (idom[w] != sdom[w]) idom[w] = idom[idom[w]];
    }

    std::vector<int> dom(n);    // back to original labels
    for (int x = 0; x < n; ++x) {
        dom[x] = et[x] != -1 ? iet[idom[et[x]]] : -1;
    }
    return dom;
}
