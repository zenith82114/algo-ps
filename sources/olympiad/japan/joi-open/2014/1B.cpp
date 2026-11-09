/*
 * JOI Open Contest, JOI Open Contest 2014 Day 1
 * B. Fortune Telling 2
 * QOJ 12777
 *
 * segment tree, sweep line
 * Date: 2026.11.11
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
constexpr int INF = 1e9+1;

class compressor {
    vector<int> v;

public:
    compressor(const vector<int>& data): v(data) {
        sort(begin(v), end(v));
        v.erase(unique(begin(v), end(v)), end(v));
    }

    int enc(int x) {
        return lower_bound(begin(v), end(v), x) - begin(v);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    vector<int> A(n), B(n), T(k);
    for (int i = 0; i < n; ++i) cin >> A[i] >> B[i];
    for (int j = 0; j < k; ++j) cin >> T[j];
    T.push_back(INF);
    compressor cps(T);

    vector<int> P(n);
    {
        segment_tree<int, ranges::max, integral_constant<int, -1>{}> max_segt(k+1);

        for (int j = 0; j < k; ++j) max_segt.set(cps.enc(T[j]), j);
        for (int i = 0; i < n; ++i) {
            int l = cps.enc(min(A[i], B[i]));
            int r = cps.enc(max(A[i], B[i]));
            P[i] = max_segt.prod(l, r);
        }
    }

    vector<int> ord(n); iota(begin(ord), end(ord), 0);
    sort(begin(ord), end(ord), [&](int i, int j) {
        if (P[i] != P[j]) return P[i] > P[j];
        return max(A[i], B[i]) > max(A[j], B[j]);
    });

    vector<int> C(n);
    {
        segment_tree<int, plus{}, integral_constant<int, 0>{}> sum_segt(k+1);

        int j = k-1;
        for (int i : ord) {
            for (; j > P[i]; --j) {
                int t = cps.enc(T[j]);
                sum_segt.set(t, sum_segt.get(t) + 1);
            }
            C[i] = sum_segt.prod(cps.enc(max(A[i], B[i])), k+1);
        }
    }

    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        bool sideA = (A[i] > B[i] || P[i] == -1);
        if (C[i]&1) sideA = !sideA;
        ans += (sideA ? A : B)[i];
    }
    cout << ans;
    return 0;
}
