/*
 * Open Cup 2020/2021 Stage 14: Grand Prix of Tokyo
 * J. Japanese Knowledge
 * QOJ 3091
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

const int FAC_RANGE = 1e6;
const int MAXN = 2.5e5+4;

array<mint, FAC_RANGE> fac, ifac;

mint binom(int n, int k) {
    assert(0 <= k && k <= n);
    return fac[n] * ifac[k] * ifac[n-k];
}

void concatenate(poly& f, poly& g) {
    if (f.empty()) f.swap(g);
    else f.insert(end(f), begin(g), end(g));
}

int a[MAXN];

poly dnc(int l, int r, int d, poly& f) {
    if (l == r) {
        mint s(0);
        for (int i = 0; i < a[l] - d; ++i) s += f[i];
        return { s };
    }
    int m = (l + r)/2;
    int W = r - m;
    int H = a[m] - d;

    if (H <= 0) {
        poly ans(m-l+1, 0);
        poly g = dnc(m+1, r, d, f);
        concatenate(ans, g);
        return ans;
    }

    poly f1(begin(f) + H, end(f));
    poly g = dnc(m+1, r, a[m], f1);
    poly temp;

    poly RL(f); RL.resize(H);
    temp.resize(H); for (int i = 0; i < H; ++i) temp[H-1-i] = binom(W-1+i, i);
    RL = convolve(RL, temp);
    RL.erase(begin(RL), begin(RL) + H-1);

    poly UL(W); for (int i = 0; i < W; ++i) UL[i] = g[i] * ifac[i];
    temp.resize(H+W-1); for (int i = 0; i < H+W-1; ++i) temp[H+W-2-i] = fac[i];
    UL = convolve(UL, temp);
    UL.erase(begin(UL), begin(UL) + W-1);
    UL.resize(H);
    for (int i = 0; i < H; ++i) UL[H-1-i] *= ifac[i];

    RL = poly_add(RL, UL);
    poly ans = dnc(l, m, d, RL);

    poly UD(g); UD.resize(W);
    temp.resize(W); for (int i = 0; i < W; ++i) temp[W-1-i] = binom(H-1+i, i);
    UD = convolve(UD, temp);
    UD.erase(begin(UD), begin(UD) + W-1);

    poly RD(H); for (int i = 0; i < H; ++i) RD[i] = f[i] * ifac[i];
    temp.resize(W+H-1); for (int i = 0; i < W+H-1; ++i) temp[W+H-2-i] = fac[i];
    RD = convolve(RD, temp);
    RD.erase(begin(RD), begin(RD) + H-1);
    RD.resize(W);
    for (int i = 0; i < W; ++i) RD[W-1-i] *= ifac[i];

    UD = poly_add(UD, RD);
    concatenate(ans, UD);
    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    fac[0] = 1;
    for (int i = 1; i < FAC_RANGE; ++i) fac[i] = fac[i-1] * i;
    ifac[FAC_RANGE-1] = fac[FAC_RANGE-1].inv();
    for (int i = FAC_RANGE-2; i >= 0; --i) ifac[i] = ifac[i+1] * (i+1);

    int n; cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    poly f(a[n], 1);
    poly ans = dnc(1, n, 0, f);
    for (int i = 0; i < n; ++i) cout << ans[i] << ' ';
    cout << 1;
    return 0;
}
