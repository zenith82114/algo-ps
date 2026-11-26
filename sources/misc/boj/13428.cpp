/*
 * 배열의 합
 * BOJ 13428
 *
 * min-plus convolution
 * Date: 2025.2.4
 */

#include<bits/stdc++.h>
#include"library/convolution.hpp"
#include"library/modint.hpp"
using namespace std;

using mint = modint<469762049>;
constexpr int MAXD = 1e5;
constexpr int lgK = 3, K = 1<<lgK;
constexpr int N = 2 * (1<<17) * K;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> a(MAXD), b(MAXD);
    for (int i = 0; i < n; ++i) { int x; cin >> x; ++a[x]; }
    for (int i = 0; i < n; ++i) { int x; cin >> x; ++b[x]; }

    vector<int> va, vb;
    vector<mint> f(N), g(N);

    for (int x = 0; x < MAXD; ++x) {
        if (a[x] >= K) va.push_back(x);
        for (int k = 0; k < K; ++k) f[x<<lgK | k] = a[x] > k? 1 : 0;
        if (b[x] >= K) vb.push_back(x);
        for (int k = 0; k < K; ++k) g[x<<lgK | k] = b[x] > (K-1 - k)? 1 : 0;
    }

    f = convolve(f, g);

    vector<int> c(2*MAXD);
    for (int x = 0; x < 2*MAXD; ++x) c[x] = f[x<<lgK | (K-1)].val;
    for (int x : va) for (int y : vb) c[x + y] += min(a[x], b[y]) - K;

    pair<int, int> ans(-1, -1);
    for (int x = 0; x < 2*MAXD; ++x) ans = max(ans, make_pair(c[x], x));
    cout << ans.first << ' ' << ans.second;
    return 0;
}
