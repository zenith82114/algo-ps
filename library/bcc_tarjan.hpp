#pragma once
#include<algorithm>
#include<vector>

struct bcc_graph {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> ord, low, stc;
    std::vector<std::vector<int>> bccs;

    bcc_graph(int n)
    : n(n), adj(n), ord(n, 0), low(n) {}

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
                    bccs.emplace_back();
                    auto& bcc = bccs.back();
                    bcc.push_back(x);
                    while (true) {
                        int u = stc.back(); stc.pop_back();
                        bcc.push_back(u);
                        if (u == y) break;
                    }
                }
            }
        }
    }

    void find_bccs() {
        int clk = 0;
        for (int x = 0; x < n; ++x) if (!ord[x]) {
            size_t old_size = bccs.size();
            dfs(-1, x, clk); stc.pop_back();
            // detect isolated vertex
            if (bccs.size() == old_size) bccs.push_back({x});
        }
    }
};
