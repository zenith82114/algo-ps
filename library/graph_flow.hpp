#pragma once
#include<algorithm>
#include<functional>
#include<limits>
#include<queue>
#include<type_traits>
#include<utility>
#include<vector>

template <class FlowType>
struct max_flow {
    int n;
    std::vector<std::vector<std::pair<int, int>>> adj;
    std::vector<FlowType> cap;
    std::vector<int> level, iter;

    max_flow(int n) : n(n), adj(n), level(n), iter(n) {}

    void add_edge(int from, int to, FlowType c) {
        adj[from].emplace_back(to, cap.size());
        cap.push_back(c);
        adj[to].emplace_back(from, cap.size());
        cap.push_back(0);
    }

    FlowType flow(int s, int t) {
        auto bfs = [&]() {
            std::fill(level.begin(), level.end(), -1); level[s] = 0;
            std::queue<int> q; q.push(s);
            while (!q.empty()) {
                int x = q.front(); q.pop();
                for (auto [y, e] : adj[x]) {
                    if (level[y] == -1 && cap[e] > 0) {
                        level[y] = level[x] + 1;
                        if (y == t) return true;
                        q.push(y);
                    }
                }
            }
            return level[t] > -1;
        };

        auto dfs = [&](auto self, int x, FlowType f = std::numeric_limits<FlowType>::max()) {
            if (x == t) return f;
            for (int& i = iter[x]; i < (int)adj[x].size(); ++i) {
                auto [y, e] = adj[x][i];
                if (level[y] == level[x] + 1 && cap[e] > 0) {
                    FlowType df = self(self, y, std::min(f, cap[e]));
                    if (df > 0) {
                        cap[e] -= df;
                        cap[e^1] += df;
                        return df;
                    }
                }
            }
            return FlowType(0);
        };

        FlowType f = 0;
        while (bfs()) {
            std::fill(iter.begin(), iter.end(), 0);
            FlowType df;
            while ((df = dfs(dfs, s)) > 0) f += df;
        }
        return f;
    }

    std::vector<bool> min_cut(int s) {
        std::vector<bool> seen(n, false);
        std::queue<int> q; q.push(s);
        while (!q.empty()) {
            int x = q.front(); q.pop();
            for (auto [y, e] : adj[x]) {
                if (!seen[y] && cap[e] > 0) {
                    seen[y] = true;
                    q.push(y);
                }
            }
        }
        return seen;
    }
};

template <class FlowType, class CostType>
struct min_cost_flow {
    int n;
    std::vector<std::vector<std::pair<int, int>>> adj;
    std::vector<FlowType> cap;
    std::vector<CostType> cost, dist, pot;
    std::vector<std::pair<int, int>> pred;
    std::vector<char> inq;

    min_cost_flow(int n) : n(n), adj(n), dist(n), pot(n), pred(n), inq(n) {}

    void add_edge(int from, int to, FlowType edge_cap, CostType edge_cost) {
        adj[from].emplace_back(to, cap.size());
        cap.push_back(edge_cap);
        cost.push_back(edge_cost);
        adj[to].emplace_back(from, cap.size());
        cap.push_back(0);
        cost.push_back(-edge_cost);
    }

    // Returns the maximum possible flow and its minimum cost.
    std::pair<FlowType, CostType> flow_max(int s, int t) {
        return plot(s, t).back();
    }

    // Returns the breakpoints of the piecewise linear cost-versus-flow function.
    // The first point is the origin (0, 0).
    // Edge costs may be negative, but the initial graph must have no negative cycle.
    // O(nm + A m log m): one SPFA, then one Dijkstra per augmenting path.
    std::vector<std::pair<FlowType, CostType>> plot(int s, int t) {
        constexpr CostType INF = std::numeric_limits<CostType>::max();
        // relax only on strict improvement beyond EPS,
        // so that rounding errors cannot create negative residual cycles
        constexpr CostType EPS = std::is_floating_point_v<CostType> ? CostType(1e-9) : CostType(0);

        // initialize vertex potentials by one SPFA from s
        std::fill(dist.begin(), dist.end(), INF); dist[s] = 0;
        std::queue<int> q; q.push(s);
        while (!q.empty()) {
            int x = q.front(); q.pop(); inq[x] = 0;
            for (auto [y, e] : adj[x]) {
                if (dist[y] > dist[x] + cost[e] + EPS && cap[e] > 0) {
                    dist[y] = dist[x] + cost[e];
                    if (!inq[y]) { q.push(y); inq[y] = 1; }
                }
            }
        }
        for (int x = 0; x < n; ++x) pot[x] = dist[x] < INF ? dist[x] : 0;

        // Dijkstra on reduced costs: cost[e] + pot[x] - pot[y] >= 0
        auto dijkstra = [&]() {
            using item = std::pair<CostType, int>;
            std::priority_queue<item, std::vector<item>, std::greater<item>> pq;
            std::fill(dist.begin(), dist.end(), INF);
            dist[s] = 0; pq.emplace(0, s);
            while (!pq.empty()) {
                auto [d, x] = pq.top(); pq.pop();
                if (d > dist[x]) continue;
                for (auto [y, e] : adj[x]) if (cap[e] > 0) {
                    CostType nd = d + cost[e] + pot[x] - pot[y];
                    if (dist[y] > nd + EPS) {
                        dist[y] = nd;
                        pred[y] = {x, e};
                        pq.emplace(nd, y);
                    }
                }
            }
            if (dist[t] == INF) return false;
            for (int x = 0; x < n; ++x) if (dist[x] < INF) pot[x] += dist[x];
            return true;
        };

        std::vector<std::pair<FlowType, CostType>> brp;
        brp.emplace_back(0, 0);
        FlowType total_flow = 0;
        CostType total_cost = 0;

        while (dijkstra()) {
            FlowType df = std::numeric_limits<FlowType>::max();
            for (int x = t; x != s; x = pred[x].first) df = std::min(df, cap[pred[x].second]);
            total_flow += df;
            for (int x = t; x != s; x = pred[x].first) {
                int e = pred[x].second;
                total_cost += cost[e] * df;
                cap[e] -= df;
                cap[e^1] += df;
            }
            brp.emplace_back(total_flow, total_cost);
        }

        return brp;
    }
};
