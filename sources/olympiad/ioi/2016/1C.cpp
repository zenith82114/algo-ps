/*
 * International Olympiad in Informatics, IOI 2016, Day 1
 * C. Shortcut
 * QOJ 2781
 *
 * binary search, two pointers
 * Date: 2026.9.5
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
constexpr i64 INF = 1e18;

vector<i64> x, a, b;
vector<int> ord_a, ord_b;

bool decide(int n, int c, i64 K) {
    i64 Xl = -INF, Xr = INF;
    i64 Yl = -INF, Yr = INF;

    auto p = begin(ord_a);
    int amin_a = -1, amin2_a = -1;
    int amax_b = -1, amax2_b = -1;

    for (int j : ord_b) {
        for (; p != end(ord_a) && a[*p] < b[j] - K; ++p) {
            int i = *p;

            if (amin_a == -1 || a[i] < a[amin_a]) amin2_a = amin_a, amin_a = i;
            else if (amin2_a == -1 || a[i] < a[amin2_a]) amin2_a = i;

            if (amax_b == -1 || b[i] > b[amax_b]) amax2_b = amax_b, amax_b = i;
            else if (amax2_b == -1 || b[i] > b[amax2_b]) amax2_b = i;
        }
        if (amin_a == -1) continue;

        int opt_a = (amin_a != j ? amin_a : amin2_a);
        int opt_b = (amax_b != j ? amax_b : amax2_b);
        if (opt_a == -1) continue;

        i64 ai = a[opt_a];
        i64 bi = b[opt_b];
        Xl = max(Xl,  bi + b[j] + c - K);
        Xr = min(Xr,  ai + a[j] - c + K);
        Yl = max(Yl, -ai + b[j] + c - K);
        Yr = min(Yr, -bi + a[j] - c + K);
    }

    if (Xl == -INF) return true;
    if (Xl > Xr || Yl > Yr) return false;

    int q1 = n;     // min { q: x[q] >= Xl - x[p] }
    int q2 = n-1;   // max { q: x[q] <= Xr - x[p] }
    int q3 = 0;     // min { q: x[q] >= Yl + x[p] }
    int q4 = -1;    // max { q: x[q] <= Yr + x[p] }

    for (int p = 0; p < n; ++p) {
        while (q1-1 >= 0 && x[q1-1] >= Xl - x[p]) --q1;
        while (q2   >= 0 && x[q2]    > Xr - x[p]) --q2;
        while (q3   < n  && x[q3]    < Yl + x[p]) ++q3;
        while (q4+1 < n  && x[q4+1] <= Yr + x[p]) ++q4;

        if (max({q1, q3, p+1}) <= min(q2, q4)) return true;
    }
    return false;
}

i64 find_shortcut(int n, vector<int> l, vector<int> d, int c) {
    x.resize(n);
    for (int i = 1; i < n; ++i) x[i] = x[i-1] + l[i-1];

    a.resize(n); b.resize(n);
    for (int i = 0; i < n; ++i) {
        a[i] = x[i] - d[i];
        b[i] = x[i] + d[i];
    }

    ord_a.resize(n);
    iota(begin(ord_a), end(ord_a), 0);
    sort(begin(ord_a), end(ord_a), [](int i, int j) { return a[i] < a[j]; });
    ord_b.resize(n);
    iota(begin(ord_b), end(ord_b), 0);
    sort(begin(ord_b), end(ord_b), [](int i, int j) { return b[i] < b[j]; });

    int amax_d = -1, amax2_d = -1;
    for (int i = 0; i < n; ++i) {
        if (amax_d == -1 || d[i] > d[amax_d]) amax2_d = amax_d, amax_d = i;
        else if (amax2_d == -1 || d[i] > d[amax2_d]) amax2_d = i;
    }

    i64 base_diam = 0;
    i64 min_a = INF;
    for (int i = 0; i < n; ++i) {
        base_diam = max(base_diam, b[i] - min_a);
        min_a = min(min_a, a[i]);
    }

    i64 lo = d[amax_d] + d[amax2_d];
    i64 hi = base_diam;
    while (lo+1 < hi) {
        i64 mid = (lo+hi)/2;
        (decide(n, c, mid) ? hi : lo) = mid;
    }
    return hi;
}
