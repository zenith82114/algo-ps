#pragma once
#include<vector>

template <typename T>
struct fenwick_tree {
    int n;
    std::vector<T> a;

    // 0-indexed and default-initialized (which must be the identity for `+`).
    fenwick_tree(int n) : n(n), a(n+1) {}

    // 0 <= i < n
    void add(int i, T x) {
        for (++i; i <= n; i += i&-i) a[i] += x;
    }

    // a[0..i] inclusive, 0 <= i < n
    // i < 0 returns zero.
    T sum(int i) {
        T s(0);
        for (++i; i > 0; i -= i&-i) s += a[i];
        return s;
    }

    // a[i..j] inclusive, 0 <= i <= j < n
    // i > j returns zero.
    T sum(int i, int j) {
        if (i > j) return T(0);
        return sum(j) - sum(i-1);
    }
};
