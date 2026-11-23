#pragma once
#include<algorithm>
#include<utility>
#include<vector>

struct bcc_graph {
    int n;
    std::vector<std::vector<std::pair<int, int>>> adj;
    std::vector<int> ord, low, stc, ste;
    std::vector<std::vector<int>> bcf, bce;

    bcc_graph(int n) : n(n), adj(n), ord(n, 0), low(n) {}

    // `id` must be unique and nonnegative.
    // Self-loops will not be included in any `bce`.
    void add_edge(int x, int y, int id) {
        adj[x].emplace_back(y, id);
        adj[y].emplace_back(x, id);
    }

    void dfs(int pe, int x, int& clk) {
        ord[x] = low[x] = ++clk;
        stc.push_back(x);

        for (auto [y, id] : adj[x]) if (id != pe) {
            if (ord[y]) {
                if (ord[y] < ord[x]) ste.push_back(id);
                low[x] = std::min(low[x], ord[y]);
            }
            else {
                ste.push_back(id);
                dfs(id, y, clk);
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

                    auto& es = bce.emplace_back();
                    while (true) {
                        int e = ste.back(); ste.pop_back();
                        es.push_back(e);
                        if (e == id) break;
                    }
                }
            }
        }
    }

    // Constructs the block-cut forest of the graph in `bcf` and `bce`.
    // `bcf` is bipartite between
    // `x < n`: original vertices ("round" nodes), and
    // `x >= n`: blocks ("square" nodes).
    // To save space, `bce[x-n]` are the edge IDs in block `x`.
    // If isolated vertices are to be their own blocks, treat them manually.
    // Self-loops are not included in any `bce`.
    void build_bcf() {
        bcf.assign(n, {}); bce.clear();
        int clk = 0;
        for (int x = 0; x < n; ++x) if (!ord[x]) {
            dfs(-1, x, clk);
            stc.pop_back();
        }
    }
};
