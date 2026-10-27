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
