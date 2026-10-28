#pragma once
#include<algorithm>
#include<vector>

struct bcc_graph {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> ord, low, stc;
    std::vector<std::vector<int>> bcf;

    bcc_graph(int n)
    : n(n), adj(n), ord(n, 0), low(n), bcf(n) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    void dfs(int px, int x, int& clk) {
        ord[x] = low[x] = ++clk;
        stc.push_back(x);

        for (int y : adj[x]) if (y != px) {
            if (ord[y]) {
                low[x] = std::min(low[x], ord[y]);
            }
            else {
                dfs(x, y, clk);
                low[x] = std::min(low[x], low[y]);

                if (ord[x] <= low[y]) {
                    int b = bcf.size();
                    bcf.push_back({x});
                    bcf[x].push_back(b);

                    while (true) {
                        int u = stc.back(); stc.pop_back();
                        bcf[b].push_back(u);
                        bcf[u].push_back(b);
                        if (u == y) break;
                    }
                }
            }
        }
    }

    // Constructs the block-cut forest of the graph.
    // Neighbors of each vertex >= `n` denote a BCC of size >= 2.
    // If isolated vertices are to be their own BCC, treat them manually.
    void build_bcf() {
        int clk = 0;
        for (int x = 0; x < n; ++x) if (!ord[x]) {
            dfs(-1, x, clk);
            stc.pop_back();
        }
    }
};
