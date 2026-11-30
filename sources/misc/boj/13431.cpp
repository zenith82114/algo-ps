/*
 * 트리 문제
 * BOJ 13431
 *
 * centroid DnC, LCA
 * Date: 2023.1.21
 */

#include<bits/stdc++.h>
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

constexpr int MAXN = 1e5;

vector<pair<int, int>> tree[MAXN];
int ord[MAXN];
ll dep[MAXN];
vector<pair<ll, int>> et;

void dfs(int px, int x) {
    ord[x] = et.size();
    et.emplace_back(dep[x], x);
    for (const auto& [y, w] : tree[x]) if (y != px) {
        dep[y] = dep[x] + w;
        dfs(x, y);
        et.emplace_back(dep[x], x);
    }
}

int sz[MAXN], ct_par[MAXN];
bool sel[MAXN];

int get_sz(int px, int x) {
    sz[x] = 1;
    for (const auto& [y, w] : tree[x]) {
        if (y != px && !sel[y]) sz[x] += get_sz(x, y);
    }
    return sz[x];
}
int ct(int px, int x, int m) {
    for (const auto& [y, w] : tree[x]) {
        if (y != px && !sel[y] && sz[y] > m) return ct(x, y, m);
    }
    return x;
}
void ctd(int pc, int x) {
    int c = ct(pc, x, get_sz(pc, x)/2);
    ct_par[c] = pc;
    sel[c] = true;
    for (const auto& [y, w] : tree[c]) if (!sel[y]) ctd(c, y);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    for (int i = 1; i < n; ++i) {
        int x, y, w; cin >> x >> y >> w;
        tree[x].emplace_back(y, w);
        tree[y].emplace_back(x, w);
    }

    dfs(-1, 0);
    static_rmq<pair<ll, int>> rmq(et);

    auto dist = [&](int x, int y) {
        int l = ord[x], r = ord[y];
        if (l > r) swap(l, r);
        int lca = rmq.get_min(l, r).second;
        return dep[x] + dep[y] - 2*dep[lca];
    };

    ct_par[0] = -1;
    ctd(-1, 0);

    vector<bool> blue(n);
    vector<int> cnt(n);
    vector<ll> sum(n);
    vector<map<int, ll>> sum_under(n);
    for (int c = 0; c < n; ++c) if (ct_par[c] != -1) {
        sum_under[ct_par[c]].emplace(c, 0);
    }

    while (q--) {
        int q, x; cin >> q >> x;

        if (q & 1) {
            if (blue[x]) continue;
            blue[x] = true;
            cnt[x]++;
            for (int c = x; ct_par[c] != -1; c = ct_par[c]) {
                int& pc = ct_par[c];
                ll d = dist(pc, x);
                cnt[pc]++;
                sum[pc] += d;
                sum_under[pc][c] += d;
            }
        } else {
            ll ans = sum[x];
            for (int c = x; ct_par[c] != -1; c = ct_par[c]) {
                int& pc = ct_par[c];
                ans += sum[pc] - sum_under[pc][c]
                    + (cnt[pc] - cnt[c]) * dist(pc, x);
            }
            cout << ans << '\n';
        }
    }

    return 0;
}
