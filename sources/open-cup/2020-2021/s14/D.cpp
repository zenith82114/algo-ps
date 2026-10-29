/*
 * Open Cup 2020/2021 Stage 14: Grand Prix of Tokyo
 * D. Do Use FFT
 * QOJ 3085
 *
 * DnC, convolution
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/convolution.hpp"
#include"library/modint.hpp"
#include"library/polynomial.hpp"
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
using mint = modint<998244353>;
using poly = vector<mint>;

const int MAXN = 2.5e5+4;

array<mint, MAXN> A, B, C;
array<poly, 4*MAXN> Q;

pair<poly, poly> build_G(int l, int r) {
    if (l == r) {
        poly D { 1, -A[l] }, U { C[l] };
        return make_pair(D, U);
    }

    int m = (l + r)/2;
    auto [DL, UL] = build_G(l, m);
    auto [DR, UR] = build_G(m+1, r);

    poly D = convolve(DL, DR);
    poly U = poly_add(convolve(UL, DR), convolve(UR, DL));
    return make_pair(D, U);
}

void build_Q(int idx, int l, int r) {
    if (l == r) {
        Q[idx] = { B[l], 1 };
        return;
    }

    int m = (l + r)/2;
    build_Q(2*idx, l, m);
    build_Q(2*idx+1, m+1, r);
    Q[idx] = convolve(Q[2*idx], Q[2*idx+1]);
}

array<mint, MAXN> ans;

void solve(int idx, int l, int r, poly h) {
    if (l == r) {
        ans[l] = h[0]*B[l] + h[1];
        return;
    }

    int m = (l + r)/2;
    int a = m - l + 1;
    int b = r - m;

    poly hl(begin(h), begin(h) + a+1);
    solve(2*idx, l, m, hl);

    poly q = Q[2*idx];
    reverse(begin(q), end(q));
    poly hr = convolve(h, q);
    hr.erase(begin(hr), begin(hr) + a);
    hr.resize(b+1);
    solve(2*idx+1, m+1, r, hr);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 1; i <= n; ++i) cin >> A[i];
    for (int i = 1; i <= n; ++i) cin >> B[i];
    for (int i = 1; i <= n; ++i) cin >> C[i];

    auto [D, U] = build_G(1, n);
    poly invD = formal_power_series_inv(D, n+1);
    poly G = convolve(U, invD);
    G.resize(n+1);

    build_Q(1, 1, n);

    solve(1, 1, n, G);
    for (int i = 1; i <= n; ++i) cout << ans[i] << ' ';
    return 0;
}
