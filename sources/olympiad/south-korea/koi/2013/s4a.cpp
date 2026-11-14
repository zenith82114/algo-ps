/*
 * 한국정보올림피아드, KOI 2013, 고등부 4. 수족관 3
 * QOJ 23181
 *
 * greedy, DnC, lazy segment tree
 * Date: 2026.11.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<int> X {0}, Y {0};
    int x, y; cin >> x >> y; // (0, 0), ignore
    for (int i = 3; i < N; i += 2) {
        cin >> x >> y >> x >> y;
        X.push_back(x); Y.push_back(y);
    }
    cin >> x >> y; // (x_end, 0), ignore
    N = X.size();

    vector<ll> val(N);
    vector<int> sz(N), par(N);
    par[0] = -1;
    {
        static_rmq<ii> rmq([&]() {
            vector<ii> init;
            for (int i = 0; i < N; ++i) init.emplace_back(Y[i], i);
            return init;
        }());

        auto dnc = [&](auto self, int& id, int l, int r, int y_prev) -> void {
            int u = id++;
            auto [y_min, k] = rmq.get_min(l, r);
            val[u] = (ll)(y_min - y_prev) * (X[r] - X[l-1]);

            sz[u] = 1;
            if (l < k) {
                int v = id;
                self(self, id, l, k-1, y_min);
                sz[u] += sz[v];
                par[v] = u;
            }
            if (k < r) {
                int v = id;
                self(self, id, k+1, r, y_min);
                sz[u] += sz[v];
                par[v] = u;
            }
        };

        int id = 0; dnc(dnc, id, 1, N-1, 0);
    }

    using S = pair<ll, int>;
    auto e = []() { return S(); };
    auto Map = [](ll f, S x) { x.first += f; return x; };

    lazy_segment_tree<S, ranges::max, e, ll, Map, plus{}, integral_constant<ll, 0>{}>
    segt([&]() {
        vector<S> init(N);
        for (int i = 0; i < N; ++i) init[i].second = i;
        return init;
    }());

    for (int u = 0; u < N; ++u) segt.apply(u, u + sz[u], val[u]);

    int K; cin >> K;
    ll ans = 0;
    while (K--) {
        auto [t, u] = segt.all_prod();
        ans += t;
        for (; u != -1 && val[u] != -1; u = par[u]) {
            segt.apply(u, u + sz[u], -val[u]);
            val[u] = -1;
        }
    }
    cout << ans;
    return 0;
}
