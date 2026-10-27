#pragma once
#include<algorithm>
#include<vector>

struct scc_graph {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> ord, low, stc;
    std::vector<char> on_stc;
    std::vector<std::vector<int>> sccs;

    scc_graph(int n)
    : n(n), adj(n), ord(n, 0), low(n), on_stc(n, 0) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
    }

    void dfs(int x, int& clk) {
        ord[x] = low[x] = ++clk;
        stc.push_back(x); on_stc[x] = 1;

        for (int y : adj[x]) {
            if (!ord[y]) {
                dfs(y, clk);
                low[x] = std::min(low[x], low[y]);
            }
            else if (on_stc[y]) {
                low[x] = std::min(low[x], ord[y]);
            }
        }
        if (ord[x] == low[x]) {
            sccs.emplace_back();
            auto& scc = sccs.back();

            while (stc.back() != x) {
                int y = stc.back();
                stc.pop_back(); on_stc[y] = 0;
                scc.push_back(y);
            }
            stc.pop_back(); on_stc[x] = 0;
            scc.push_back(x);
        }
    }

    // Fills `sccs` in topological order.
    void find_sccs() {
        int clk = 0;
        for (int x = 0; x < n; ++x) if (!ord[x]) dfs(x, clk);
        // Tarjan's finds SCCs in anti-topological order.
        std::reverse(begin(sccs), end(sccs));
    }
};
