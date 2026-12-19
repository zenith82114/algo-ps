#pragma once
#include<algorithm>
#include<vector>

template <class T, class Op = std::less<T>>
struct static_rmq {
    int n, lgn;
    std::vector<std::vector<T>> b;

    static_rmq(const std::vector<T>& a) {
        n = a.size();
        lgn = 0; while ((1<<lgn) < n) ++lgn;
        b.resize(lgn+1, std::vector<T>(n));
        b[0] = a;

        for (int i = 0; i < lgn; ++i)
        for (int j = 0; j + (1<<i) < n; ++j) {
            b[i+1][j] = std::min(b[i][j], b[i][j + (1<<i)], Op{});
        }
    }

    // `min(a[l], ..., a[r])` inclusive.
    T get(int l, int r) {
        int d = r - l + 1;
        int i = lgn; while (~d>>i & 1) --i;
        return std::min(b[i][l], b[i][r - (1<<i) + 1], Op{});
    }
};
