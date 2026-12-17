#pragma once
#include<queue>
#include<utility>
#include<vector>

struct bipartite_matching {
    const int INF = 1e9;

    int nL, nR;
    std::vector<std::vector<int>> adj;
    std::vector<int> mateL, mateR, level;

    bipartite_matching(int nL, int nR)
      : nL(nL), nR(nR), adj(nL), mateL(nL, -1), mateR(nR, -1), level(nL) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
    }

    bool bfs() {
        std::queue<int> q;
        for (int x = 0; x < nL; ++x) {
            if (mateL[x] == -1) {
                level[x] = 0;
                q.push(x);
            }
            else level[x] = INF;
        }

        bool found = false;
        while (!q.empty()) {
            int x = q.front(); q.pop();

            for (int y : adj[x]) {
                int z = mateR[y];
                if (z == -1) found = true;
                else if (level[z] == INF) {
                    level[z] = level[x] + 1;
                    q.push(z);
                }
            }
        }
        return found;
    }

    int dfs(int x) {
        for (int y : adj[x]) {
            int z = mateR[y];
            if (z == -1 || (level[z] == level[x] + 1 && dfs(z))) {
                mateL[x] = y;
                mateR[y] = x;
                return 1;
            }
        }
        level[x] = INF;
        return 0;
    }

    std::vector<std::pair<int, int>> max_matching() {
        while (bfs()) {
            for (int x = 0; x < nL; ++x) if (mateL[x] == -1) dfs(x);
        }

        std::vector<std::pair<int, int>> matching;
        for (int x = 0; x < nL; ++x) {
            if (mateL[x] != -1) matching.emplace_back(x, mateL[x]);
        }
        return matching;
    }
};

struct incremental_bipartite_matching {
    int nL, nR;
    std::vector<std::vector<int>> adj;
    std::vector<int> mateL, mateR, vis;
    int clk;

    incremental_bipartite_matching(int nL, int nR)
      : nL(nL), nR(nR), adj(nL), mateL(nL, -1), mateR(nR, -1),
        vis(nL, 0), clk(0) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
    }

    bool augment(int x) {
        vis[x] = clk;
        for (int y : adj[x]) {
            int z = mateR[y];
            if (z == -1 || (vis[z] != clk && augment(z))) {
                mateL[x] = y; mateR[y] = x;
                return true;
            }
        }
        return false;
    }

    bool match(int x) {
        if (mateL[x] != -1) return false;
        ++clk; return augment(x);
    }
};
