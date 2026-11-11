#pragma once
#include<cassert>
#include<vector>
#include"convolution.hpp"

// Returns `c[0]..c[L]` with minimum `L`
// such that `c[0] = 1` and `\sum_{j=0}^L c[j]*a[i-j] = 0` for all `L <= i < a.size()`.
// At least 2L terms (`a[0]..a[2L-1]`) are required to guarantee correctness
// if the minimal recurrence is known to have length at most `L`.
// Berlekamp-Massey O(n^2).
template <class T>
std::vector<T> minimal_linear_recurrence(const std::vector<T>& a) {
    const int n = a.size();
    if (n == 0) return {};

    std::vector<T> c(n+1, 0), b(n+1, 0); c[0] = 1; b[0] = 1;
    int L = 0, m = 1;
    T oldd(1);

    for (int i = 0; i < n; ++i) {
        T d = a[i];
        for (int j = 1; j <= L; ++j) d += c[j] * a[i - j];

        if (d == 0) ++m;
        else if (2*L <= i) {
            std::vector<T> oldc(c);
            T f = d / oldd;
            for (int j = m; j < n; ++j) c[j] -= f * b[j - m];
            L = i+1 - L;
            b = oldc;
            oldd = d;
            m = 1;
        }
        else {
            T f = d / oldd;
            for (int j = m; j < n; ++j) c[j] -= f * b[j - m];
            ++m;
        }
    }

    c.resize(L+1);
    return c;
}

// Returns `a[k]`, given `a[0]..a[n-1]` and `c[0]..c[n]`
// such that `c[0] = 1` and `\sum_{j=0}^n c[j]*a[i-j] = 0` for all `i >= n`.
// Bostan-Mori O(n log n log k).
template <class T>
T kth_of_linear_recurrence(const std::vector<T>& a, std::vector<T> c, long long k) {
    size_t n = a.size();
    assert(c.size() == n+1 && c[0] == 1);

    std::vector<T> p = convolve(a, c); p.resize(n);

    for (; k > 0; k >>= 1) {
        std::vector<T> cm(c);
        for (size_t i = 1; i < cm.size(); i += 2) cm[i] = -cm[i];

        p = convolve(p, cm);
        std::vector<T> newp;
        for (size_t i = k&1; i < p.size(); i += 2) newp.push_back(p[i]);
        p.swap(newp);

        c = convolve(c, cm);
        std::vector<T> newc;
        for (size_t i = 0; i < c.size(); i += 2) newc.push_back(c[i]);
        c.swap(newc);
    }

    return p[0]/c[0];
}
