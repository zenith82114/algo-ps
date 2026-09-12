/*
 * JOI Open Contest, JOI Open Contest 2014 Day 1
 * B. Fortune Telling 2
 * QOJ 12777
 *
 * segment tree, sweep line
 * Date: 2026.9.12
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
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

class max_seg_tree {
    vector<int> ar;
    int n;

public:
    max_seg_tree(int sz) {
        n = 1; while (n < sz) n *= 2;
        ar.assign(2*n, -1);
    }

    void set(int i, int x) {
        ar[i |= n] = x;
        for (; i > 1; i >>= 1) ar[i>>1] = max(ar[i], ar[i^1]);
    }

    int query(int i, int j) {
        if (i > j) return -1;
        int ans = -1;
        for (i |= n, j |= n; i <= j; i >>= 1, j >>= 1) {
            if ( i&1) ans = max(ans, ar[i++]);
            if (~j&1) ans = max(ans, ar[j--]);
        }
        return ans;
    }
};

class sum_seg_tree {
    vector<int> ar;
    int n;

public:
    sum_seg_tree(int sz) {
        n = 1; while (n < sz) n *= 2;
        ar.assign(2*n, 0);
    }

    void add(int i, int x) { for (i |= n; i; i >>= 1) ar[i] += x; }

    int query(int i, int j) {
        int ans = 0;
        for (i |= n, j |= n; i <= j; i >>= 1, j >>= 1) {
            if ( i&1) ans += ar[i++];
            if (~j&1) ans += ar[j--];
        }
        return ans;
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
    max_seg_tree max_segt(k+1);

    for (int j = 0; j < k; ++j) max_segt.set(cps.enc(T[j]), j);
    for (int i = 0; i < n; ++i) {
        int l = cps.enc(min(A[i], B[i]));
        int r = cps.enc(max(A[i], B[i]));
        P[i] = max_segt.query(l, r-1);
    }

    vector<int> ord(n); iota(begin(ord), end(ord), 0);
    sort(begin(ord), end(ord), [&](int i, int j) {
        if (P[i] != P[j]) return P[i] > P[j];
        return max(A[i], B[i]) > max(A[j], B[j]);
    });

    vector<int> C(n);
    sum_seg_tree sum_segt(k+1);

    int j = k-1;
    for (int i : ord) {
        for (; j > P[i]; --j) sum_segt.add(cps.enc(T[j]), 1);
        C[i] = sum_segt.query(cps.enc(max(A[i], B[i])), k);
    }

    i64 ans = 0;
    for (int i = 0; i < n; ++i) {
        bool sideA = (A[i] > B[i] || P[i] == -1);
        if (C[i]&1) sideA = !sideA;
        ans += (sideA ? A : B)[i];
    }
    cout << ans;
    return 0;
}
