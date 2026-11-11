#pragma once
#include<algorithm>
#include<queue>
#include<utility>
#include<vector>

struct gm_graph {
    int n, NIL;
    std::vector<std::vector<int>> adj;
    std::vector<int> mate, vis, par, base, upd;
    // base[x] := base of outermost blossom that contains x
    std::vector<char> mark;
    int tag = 0;

    // 0-indexed vertices.
    gm_graph(int n) :
        n(n), NIL(n), adj(n),
        mate(n+1, NIL), vis(n+1), par(n+1), base(n+1), upd(n+1, 0),
        mark(n+1) {}

    void add_edge(int x, int y) {
        if (x == y) return;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    int lca(int x, int y) {
        ++tag;
        while (true) {
            if (x != NIL) {
                if (upd[x] == tag) return x;
                upd[x] = tag;
                x = base[par[mate[x]]];
            }
            std::swap(x, y);
        }
    }

    // Creates and marks paths along both ways around a blossom.
    void mark_path(int x, int a, int child) {
        for (; base[x] != a; x = par[mate[x]]) {
            mark[base[x]] = mark[base[mate[x]]] = 1;
            par[x] = child; child = mate[x];
        }
    }

    bool bfs(int root) {
        for (int x = 0; x <= n; ++x) {
            vis[x] = -1; par[x] = NIL;
            base[x] = x;
        }
        std::queue<int> q;
        vis[root] = 0; q.push(root);

        while (!q.empty()) {
            int x = q.front(); q.pop();

            for (int y : adj[x]) {
                if (vis[y] == -1) {
                    vis[y] = 1; par[y] = x;

                    if (mate[y] == NIL) {                       // augmenting path found
                        while (y != NIL) {
                            int py = par[y], ny = mate[py];
                            mate[y] = py; mate[py] = y;
                            y = ny;
                        }
                        return true;
                    }
                    vis[mate[y]] = 0; q.push(mate[y]);          // expand tree
                }
                else if (vis[y] == 0 && base[x] != base[y]) {   // blossom
                    int a = lca(base[x], base[y]);
                    std::fill(mark.begin(), mark.end(), 0);
                    mark_path(x, a, y);
                    mark_path(y, a, x);

                    for (int z = 0; z < n; ++z) if (mark[base[z]]) {
                        base[z] = a;
                        if (vis[z] == 1) { vis[z] = 0; q.push(z); }
                    }
                }
            }
        }
        return false;
    }

    // Finds a maximum-cardinality matching and returns its size.
    // The matching can be found in `gm_graph::mate`. (-1 if unmatched)
    int maximum_matching() {
        std::fill(mate.begin(), mate.end(), NIL);
        std::fill(upd.begin(), upd.end(), 0);
        tag = 0;

        int sz = 0;
        for (int x = 0; x < n; ++x) if (mate[x] == NIL && bfs(x)) ++sz;
        for (int& m : mate) if (m == NIL) m = -1;
        return sz;
    }
};
