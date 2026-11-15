#pragma once
#include<algorithm>
#include<utility>
#include<vector>

// Returns a directed Eulerian path as a permutation of `0 .. |edges|-1`, or empty if none.
// Assumes 0-indexed vertices `0 .. n-1`.
// O(n + m) Hierholzer.
std::vector<int> eulerian_path_directed(int n, const std::vector<std::pair<int, int>>& edges) {
    const int m = edges.size();
    if (m == 0) return {};

    std::vector<std::vector<std::pair<int, int>>> adj(n);
    std::vector<int> bal(n, 0);  // outdeg - indeg
    for (int i = 0; i < m; ++i) {
        auto [x, y] = edges[i];
        adj[x].emplace_back(i, y);
        ++bal[x], --bal[y];
    }

    int s = edges[0].first, starts = 0;
    for (int x = 0; x < n; ++x) {
        if (bal[x] == 1) s = x, ++starts;
        else if (bal[x] != 0 && bal[x] != -1) return {};
    }
    if (starts > 1) return {};

    std::vector<std::pair<int, int>> st{{-1, s}};
    std::vector<int> ep;
    while (!st.empty()) {
        auto [i, x] = st.back();
        if (!adj[x].empty()) {
            st.push_back(adj[x].back());
            adj[x].pop_back();
        } else {
            ep.push_back(i);
            st.pop_back();
        }
    }
    ep.pop_back();  // dummy -1
    if ((int)ep.size() < m) return {};  // not connected
    std::reverse(ep.begin(), ep.end());
    return ep;
}

// Returns an undirected Eulerian path as a permutation of `0 .. |edges|-1`, or empty if none.
// If `start != nullptr`, sets `*start` to the start vertex:
// the smallest-ID odd-degree vertex (if any) or `edges[0].first` (if none).
// Assumes 0-indexed vertices `0 .. n-1`.
// O(n + m) Hierholzer.
std::vector<int> eulerian_path_undirected(int n, const std::vector<std::pair<int, int>>& edges, int *start = nullptr) {
    const int m = edges.size();
    if (m == 0) return {};

    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = edges[i];
        adj[x].emplace_back(i, y);
        adj[y].emplace_back(i, x);
    }

    int s = edges[0].first, odd = 0;
    for (int x = n-1; x >= 0; --x) {
        if (adj[x].size() & 1) s = x, ++odd;
    }
    if (odd != 0 && odd != 2) return {};

    std::vector<bool> del(m, false);
    std::vector<std::pair<int, int>> st{{-1, s}};
    std::vector<int> ep;
    while (!st.empty()) {
        auto [i, x] = st.back();
        while (!adj[x].empty() && del[adj[x].back().first]) adj[x].pop_back();
        if (!adj[x].empty()) {
            del[adj[x].back().first] = true;
            st.push_back(adj[x].back());
            adj[x].pop_back();
        } else {
            ep.push_back(i);
            st.pop_back();
        }
    }
    ep.pop_back();  // dummy -1
    if ((int)ep.size() < m) return {};  // not connected
    std::reverse(ep.begin(), ep.end()); // so path starts at s
    if (start) *start = s;
    return ep;
}
