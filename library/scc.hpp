#pragma once
#include<algorithm>
#include<vector>

struct scc_graph {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> ord, low, stc;
    std::vector<char> on_stc;

    scc_graph(int n)
    : n(n), adj(n), ord(n, 0), low(n), on_stc(n, 0) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
    }

    void dfs(int x, int& clk, int& id, std::vector<int>& scc_ids) {
        ord[x] = low[x] = ++clk;
        stc.push_back(x); on_stc[x] = 1;

        for (int y : adj[x]) {
            if (!ord[y]) {
                dfs(y, clk, id, scc_ids);
                low[x] = std::min(low[x], low[y]);
            }
            else if (on_stc[y]) {
                low[x] = std::min(low[x], ord[y]);
            }
        }
        if (ord[x] == low[x]) {
            while (stc.back() != x) {
                int y = stc.back();
                stc.pop_back(); on_stc[y] = 0;
                scc_ids[y] = id;
            }
            stc.pop_back(); on_stc[x] = 0;
            scc_ids[x] = id;
            ++id;
        }
    }

    // Returns topologically ordered SCC IDs (0-based) of the vertices.
    std::vector<int> get_scc_id() {
        std::vector<int> scc_ids(n);
        int clk = 0, id = 0;
        for (int x = 0; x < n; ++x) if (!ord[x]) dfs(x, clk, id, scc_ids);

        // Tarjan's finds SCCs in anti-topological order.
        for (int x = 0; x < n; ++x) scc_ids[x] = id - 1 - scc_ids[x];
        return scc_ids;
    }
};
