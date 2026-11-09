/*
 * JOI 2018/2019 Spring Camp Day 1
 * A. Examination
 * QOJ 62
 *
 * Fenwick tree, sweep line
 * Date: 2026.11.11
 */

#include<bits/stdc++.h>
#include"library/fenwick_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> S(n), T(n), X(q), Y(q), Z(q);
    vector<int> case1, case2;
    for (int i = 0; i < n; ++i) cin >> S[i] >> T[i];
    for (int j = 0; j < q; ++j) {
        cin >> X[j] >> Y[j] >> Z[j];
        (X[j] + Y[j] >= Z[j] ? case1 : case2).push_back(j);
    }
    vector<int> ord(n); iota(begin(ord), end(ord), 0);

    vector<int> sS(S); sort(begin(sS), end(sS));
    vector<int> sT(T); sort(begin(sT), end(sT));
    auto encS = [&](int s) { return lower_bound(begin(sS), end(sS), s) - begin(sS); };
    auto encT = [&](int t) { return lower_bound(begin(sT), end(sT), t) - begin(sT); };

    vector<int> ans(q);

    {
        sort(begin(ord), end(ord), [&](int a, int b) { return S[a] > S[b]; });
        sort(begin(case1), end(case1), [&](int a, int b) { return X[a] > X[b]; });
        fenwick_tree<int> bit(n);

        int i = 0;
        for (int j : case1) {
            for (; i < n && S[ord[i]] >= X[j]; ++i) bit.add(encT(T[ord[i]]), 1);
            ans[j] = i - bit.sum(encT(Y[j]) -1);
        }
    }
    {
        sort(begin(ord), end(ord), [&](int a, int b) { return S[a] + T[a] > S[b] + T[b]; });
        sort(begin(case2), end(case2), [&](int a, int b) { return Z[a] > Z[b]; });
        fenwick_tree<int> bitS(n), bitT(n);

        int i = 0;
        for (int j : case2) {
            for (; i < n && S[ord[i]] + T[ord[i]] >= Z[j]; ++i) {
                bitS.add(encS(S[ord[i]]), 1), bitT.add(encT(T[ord[i]]), 1);
            }
            ans[j] = i - bitS.sum(encS(X[j]) -1) - bitT.sum(encT(Y[j]) -1);
        }
    }

    for (int ansj : ans) cout << ansj << '\n';
    return 0;
}
