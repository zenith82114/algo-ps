#pragma once
#include<utility>
#include<vector>

// 0-indexed elements. Path compression and union-by-size enabled.
struct union_find {
    int n;
    std::vector<int> p;

    union_find(int n) : n(n), p(n, -1) {}

    int root(int x) {
        if (p[x] < 0) return x;
        return p[x] = root(p[x]);
    }

    bool same(int x, int y) {
        return root(x) == root(y);
    }

    // Returns the (new) component's root.
    int merge(int x, int y) {
        x = root(x), y = root(y);
        if (x == y) return x;
        if (-p[x] < -p[y]) std::swap(x, y);
        p[x] += p[y];
        p[y] = x;
        return x;
    }

    // Returns the size of the component containing x.
    int get_size(int x) {
        return -p[root(x)];
    }
};

// 0-indexed elements. Supports undoing merges in LIFO manner.
struct rollback_union_find {
    int n;
    std::vector<int> p;
    std::vector<std::pair<int, int>> logs;

    rollback_union_find(int n) : n(n), p(n, -1) {}

    int root(int x) {
        return p[x] < 0 ? x : root(p[x]);
    }

    bool same(int x, int y) {
        return root(x) == root(y);
    }

    // Returns the (new) component's root.
    int merge(int x, int y) {
        x = root(x), y = root(y);
        if (x == y) return x;
        if (-p[x] < -p[y]) std::swap(x, y);
        logs.emplace_back(y, p[y]);
        p[x] += p[y];
        p[y] = x;
        return x;
    }

    // Cancels the last merge.
    void rollback() {
        if (logs.empty()) return;
        auto [y, q] = logs.back(); logs.pop_back();
        int x = p[y];
        p[y] = q;
        p[x] -= p[y];
    }

    // Returns the size of the component containing x.
    int get_size(int x) {
        return -p[root(x)];
    }
};
