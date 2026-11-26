/*
 * 트리와 소수
 * BOJ 14176
 *
 * centroid decomposition, convolution
 * Date: 2023.6.23
 */

#include<bits/stdc++.h>
#include"library/convolution.hpp"
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct tree {
    int n;
    vector<vector<int>> adj;
    vector<int> sz;
    vector<char> sel;
    vector<ll> cnt;

    tree(int n) : n(n), adj(n), sz(n), sel(n), cnt(n) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    int dfs(int px, int x, int d, vector<ll>& f) {
        sz[x] = 1;
        if ((int)f.size() == d) f.push_back(0);
        f[d]++;

        for (int y : adj[x]) if (y != px && !sel[y]) {
            sz[x] += dfs(x, y, d+1, f);
        }
        return sz[x];
    }

    int get_centroid(int px, int x, int m) {
        for (int y : adj[x]) if (y != px && !sel[y] && sz[y] > m) {
            return get_centroid(x, y, m);
        }
        return x;
    }

    vector<ll> centroid_dnc(int pc = 0, int x = 1) {
        vector<ll> fx {0};
        int c = get_centroid(pc, x, dfs(pc, x, 1, fx) / 2);
        sel[c] = 1;

        vector<vector<ll>> v;
        for (int y : adj[c]) if (!sel[y]) v.push_back(centroid_dnc(c, y));

        sort(v.begin(), v.end(), [](const vector<ll>& f1, const vector<ll>& f2) {
            return f1.size() < f2.size();
        });

        vector<ll> g {1};
        for (const auto& fy : v) {
            auto h = convolve(g, fy);
            for (size_t i = 0; i < h.size(); ++i) cnt[i] += h[i];
            if (g.size() < fy.size()) g.resize(fy.size());
            for (size_t i = 0; i < fy.size(); ++i) g[i] += fy[i];
        }

        return fx;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    tree T(n+1);
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        T.add_edge(x, y);
    }
    T.centroid_dnc();

    ll ans = 0;
    ll nC2 = (ll)n*(n-1)/2;
    auto spf = prime_sieve(n).first;
    for (int i = 2; i < n; ++i) if (spf[i] == i) ans += T.cnt[i];
    cout << (double)ans/nC2;
    return 0;
}
