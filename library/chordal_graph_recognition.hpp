#pragma once
#include<algorithm>
#include<list>
#include<queue>
#include<set>
#include<utility>
#include<vector>

struct graph {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<std::set<int>> adj_set;

    graph(int n) : n(n), adj(n), adj_set(n) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
        adj[y].push_back(x);
        adj_set[x].insert(y);
        adj_set[y].insert(x);
    }

    // O(n + m) by partition refinement.
    std::vector<int> lexicographic_bfs() {
        struct bucket {
            std::list<int> ls;
            int upd = -1;   // last pivot that split this bucket
        };
        std::list<bucket> buckets;
        std::vector<std::list<bucket>::iterator> bucket_iter(n);
        std::vector<std::list<int>::iterator> list_iter(n);

        buckets.emplace_back();
        auto& b0 = buckets.back();
        for (int x = 0; x < n; ++x) {
            b0.ls.push_back(x);
            bucket_iter[x] = buckets.begin();
        }
        list_iter[0] = b0.ls.begin();
        for (int x = 1; x < n; ++x) list_iter[x] = next(list_iter[x-1]);

        std::vector<char> visited(n, 0);
        std::vector<int> ord;

        while (!buckets.empty()) {
            auto& bx = buckets.front();
            if (bx.ls.empty()) { buckets.pop_front(); continue; }
            int x = bx.ls.front(); bx.ls.pop_front();
            ord.push_back(x);
            visited[x] = 1;

            for (int y : adj[x]) if (!visited[y]) {
                auto& by = bucket_iter[y];
                if (by->upd != x) {
                    buckets.emplace(by); // new bucket just before by
                    by->upd = x;
                }
                by->ls.erase(list_iter[y]);
                (--by)->ls.push_front(y);
                list_iter[y] = by->ls.begin();
            }
        }

        return ord;
    }

    // Returns {true, a PEO} or {false, a hole (chordless cycle of length >= 4)}.
    // O(m log n).
    std::pair<bool, std::vector<int>> is_chordal() {
        auto ord = lexicographic_bfs();
        std::vector<int> pos(n);
        for (int i = 0; i < n; ++i) pos[ord[i]] = i;

        for (int x : ord) {
            int w = -1;
            for (int y : adj[x]) {
                if (pos[y] < pos[x] && (w == -1 || pos[w] < pos[y])) w = y;
            }
            if (w == -1) continue;

            for (int y : adj[x]) {
                if (pos[y] < pos[x] && y != w && !adj_set[w].count(y)) {
                    // path w-x-y is found such that there is no edge (w,y)
                    // close it into hole by BFS
                    std::vector<int> pred(n, -2);
                    pred[x] = -3;
                    for (int u : adj[x]) if (u != w && u != y) pred[u] = -3;

                    std::queue<int> q;
                    pred[w] = -1; q.push(w);
                    while (!q.empty()) {
                        int u = q.front(); q.pop();
                        for (int v : adj[u]) if (pred[v] == -2) {
                            pred[v] = u; q.push(v);
                        }
                    }

                    std::vector<int> cyc {x};
                    for (int u = y; u != -1; u = pred[u]) cyc.push_back(u);
                    return {false, cyc};
                }
            }
        }

        std::reverse(ord.begin(), ord.end());
        return {true, ord};
    }
};
