/*
 * Central Europe Olympiad in Informatics, CEOI 2019, Day 1
 * B. Dynamic Diameter
 * QOJ 943
 *
 * Euler tour, lazy segment tree
 * Date: 2026.11.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
constexpr int MAXN = 1e5+4;

struct S {
    bool valid;
    ll v0, v1, v2, v3, v4;
};
S op(S l, S r) {
    if (!l.valid) return r;
    if (!r.valid) return l;
    S x;
    x.valid = true;
    x.v0 = max(l.v0, r.v0);
    x.v1 = max(l.v1, r.v1);
    x.v2 = max({l.v2, r.v2, l.v0 + r.v1});
    x.v3 = max({l.v3, r.v3, l.v1 + r.v0});
    x.v4 = max({l.v4, r.v4, l.v0 + r.v3, l.v2 + r.v0});
    return x;
}
S e() { return {false, 0, 0, 0, 0, 0}; }
S Map(ll f, S x) {
    x.v0 += f;
    x.v1 -= 2*f;
    x.v2 -= f;
    x.v3 -= f;
    return x;
}

struct edge { int x, y; ll w; } edg[MAXN];
vector<pair<int, ll> > adj[MAXN];
array<int, MAXN> par, st, fi;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; ll mod_w; cin >> n >> q >> mod_w;
    for (int i = 0; i < n-1; ++i) {
        auto& [x, y, w] = edg[i]; cin >> x >> y >> w;
        adj[x].emplace_back(y, w);
        adj[y].emplace_back(x, w);
    }

    auto dfs = [&](auto self, int px, int x, ll d, vector<S>& et) -> void {
        par[x] = px;
        st[x] = et.size();
        et.push_back({true, d, -2*d, -d, -d, 0});
        for (const auto& [y, w] : adj[x]) if (y != px) {
            self(self, x, y, d + w, et);
            et.push_back({true, d, -2*d, -d, -d, 0});
        }
        fi[x] = et.size();
    };

    lazy_segment_tree<S, op, e, ll, Map, plus{}, integral_constant<ll, 0>{}>
    segt([&]() {
        vector<S> init;
        dfs(dfs, 0, 1, 0, init);
        return init;
    }());

    for (int i = 0; i < n-1; ++i) {
        auto& [x, y, w] = edg[i];
        if (x == par[y]) swap(x, y);
    }

    ll id, nw, ans = 0;
    while (q--) {
        cin >> id >> nw;
        id = (id + ans) % (n-1);
        nw = (nw + ans) % mod_w;

        int x = edg[id].x;
        ll delta = nw - edg[id].w;
        edg[id].w = nw;
        segt.apply(st[x], fi[x], delta);
        ans = segt.all_prod().v4;
        cout << ans << '\n';
    }

    return 0;
}
