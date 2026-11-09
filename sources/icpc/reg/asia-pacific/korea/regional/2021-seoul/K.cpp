/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Seoul 2021
 * K. Stock Price Prediction
 * QOJ 1964
 *
 * KMP, segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int m, n; cin >> m >> n;
    vector<int> x(m), y(n);
    for (int& i : x) cin >> i;
    for (int& i : y) cin >> i;
    auto compress = [] (vector<int>& v) {
        auto sv(v); sort(sv.begin(), sv.end());
        sv.erase(unique(sv.begin(), sv.end()), sv.end());
        for (int& x : v) {
            x = distance(sv.begin(), lower_bound(sv.begin(), sv.end(), x));
        }
    };
    compress(x); compress(y);

    segment_tree<int, plus<int>{}, integral_constant<int, 0>{}> segt(n);
    vector<pair<int, int>> memo(m);
    vector<int> ff(m), ans;

    auto ins = [&](int i) { segt.set(i, segt.get(i) + 1); };
    auto del = [&](int i) { segt.set(i, segt.get(i) - 1); };
    auto query = [&](int i) {
        return make_pair(segt.prod(0, i), segt.get(i));
    };

    for (int i = 0; i < m; ++i) {
        memo[i] = query(x[i]);
        ins(x[i]);
    }

    fill(segt.d.begin(), segt.d.end(), 0);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j > 0 && memo[j] != query(x[i])) {
            int nj = ff[j-1];
            for (; j > nj; --j) del(x[i-j]);
        }
        if (memo[j] == query(x[i])) {
            ++j; ins(x[i]);
        }
        ff[i] = j;
    }

    fill(segt.d.begin(), segt.d.end(), 0);
    for (int i = 0, j = 0; i < n; ++i) {
        while (j > 0 && memo[j] != query(y[i])) {
            int nj = ff[j-1];
            for (; j > nj; --j) del(y[i-j]);
        }
        if (memo[j] == query(y[i])) {
            ++j; ins(y[i]);
        }
        if (j == m) {
            ans.push_back(i-m+2);
            int nj = ff[m-1];
            for (; j > nj; --j) del(y[i+1-j]);
        }
    }

    if (ans.empty()) cout << 0;
    else for (int a : ans) cout << a << ' ';
    return 0;
}
