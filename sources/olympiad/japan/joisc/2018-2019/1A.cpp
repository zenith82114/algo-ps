/*
 * JOI 2018/2019 Spring Camp Day 1
 * A. Examination
 * QOJ 62
 *
 * segment tree, sweep line
 * Date: 2026.10.4
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

struct fenwick_tree {
    int n;
    vector<int> ar;

    fenwick_tree(int n) : n(n), ar(n+1, 0) {}

    void add(int i) {
        for (; i <= n; i += i&-i) ar[i]++;
    }

    int sum(int i) {
        int s = 0;
        for (; i > 0; i -= i&-i) s += ar[i];
        return s;
    }

    int sum(int i, int j) { return sum(j) - sum(i-1); }
};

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
        fenwick_tree bit(n);

        int i = 0;
        for (int j : case1) {
            for (; i < n && S[ord[i]] >= X[j]; ++i) bit.add(encT(T[ord[i]])+1);
            ans[j] = i - bit.sum(encT(Y[j]));
        }
    }
    {
        sort(begin(ord), end(ord), [&](int a, int b) { return S[a] + T[a] > S[b] + T[b]; });
        sort(begin(case2), end(case2), [&](int a, int b) { return Z[a] > Z[b]; });
        fenwick_tree bitS(n), bitT(n);

        int i = 0;
        for (int j : case2) {
            for (; i < n && S[ord[i]] + T[ord[i]] >= Z[j]; ++i) {
                bitS.add(encS(S[ord[i]])+1), bitT.add(encT(T[ord[i]])+1);
            }
            ans[j] = i - bitS.sum(encS(X[j])) - bitT.sum(encT(Y[j]));
        }
    }

    for (int ansj : ans) cout << ansj << '\n';
    return 0;
}
