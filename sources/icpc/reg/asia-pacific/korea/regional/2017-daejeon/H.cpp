/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Daejeon 2017
 * H. Rock Paper Scissors
 * BOJ 14958
 *
 * convolution
 * Date: 2026.12.20
 */

#include<bits/stdc++.h>
#include"library/convolution.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    string s, t; cin >> s >> t;
    reverse(t.begin(), t.end());
    vector<int> c(n);

    for (auto u : {"RP", "PS", "SR"}) {
        char lose = u[0], win = u[1];
        vector<ll> f(n), g(m);
        for (int i = 0; i < n; ++i) f[i] = s[i] == lose;
        for (int j = 0; j < m; ++j) g[j] = t[j] == win;
        auto h = convolve(f, g);
        for (int i = 0; i < n; ++i) c[i] += h[i + m - 1];
    }
    cout << *max_element(c.begin(), c.end());
    return 0;
}
