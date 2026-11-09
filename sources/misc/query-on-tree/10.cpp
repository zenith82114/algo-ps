/*
 * 트리와 쿼리 10
 * QOJ 18813
 *
 * HLD, segment tree (maximum subarray sum monoid)
 * Date: 2026.11.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
constexpr int MAXN = 1e5+4;

array<vector<int>, MAXN> gph;
array<int, MAXN> par, sz, dep, ch_no, ch_dep, ord;

int dfs(int px, int x) {
    par[x] = px;
    sz[x] = 1;
    dep[x] = dep[px] + 1;
    for (int y : gph[x]) if (y != px) sz[x] += dfs(x, y);
    return sz[x];
}

void hld(int x, int cn, int cd) {
    static int clk = 0;
    ch_no[x] = cn;
    ch_dep[x] = cd;
    ord[x] = clk++;

    int hy = 0;
    for (int y : gph[x]) {
        if (y != par[x] && sz[hy] < sz[y]) hy = y;
    }
    if (hy) hld(hy, cn, cd);
    for (int y : gph[x]) {
        if (y != par[x] && y != hy) hld(y, y, cd+1);
    }
}

struct S {
    int len, sum, lmx, rmx, mx;
};
S op(S l, S r) {
    if (!l.len) return r;
    if (!r.len) return l;
    S x;
    x.len = l.len + r.len;
    x.sum = l.sum + r.sum;
    x.lmx = max(l.lmx, l.sum + r.lmx);
    x.rmx = max(r.rmx, r.sum + l.rmx);
    x.mx = max(max(l.mx, r.mx), l.rmx + r.lmx);
    return x;
}
S e() { return S{0, 0, 0, 0, 0}; }
int Id() { return 10001; }
S Map(int f, S x) {
    if (f == Id()) return x;
    x.sum = f * x.len;
    x.lmx = x.rmx = x.mx = max(0, x.sum);
    return x;
}
int Compose(int f, int g) { return f != Id() ? f : g; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> wgt(n+1);
    for (int x = 1; x <= n; ++x) cin >> wgt[x];

    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        gph[x].push_back(y);
        gph[y].push_back(x);
    }
    sz[0] = dep[0] = 0;
    dfs(0, 1);
    hld(1, 1, 0);

    lazy_segment_tree<S, op, e, int, Map, Compose, Id> segt([&]() {
        vector<S> init(n);
        for (int x = 1; x <= n; ++x) {
            S s{}; s.len = 1;
            init[ord[x]] = Map(wgt[x], s);
        }
        return init;
    }());

    int m; cin >> m;
    while (m--) {
        int q; cin >> q;
        if (q&1) {
            int x, y; cin >> x >> y;
            S sx = e(), sy = e();
            while (ch_no[x] != ch_no[y]) {
                if (ch_dep[x] > ch_dep[y]) {
                    sx = op(segt.prod(ord[ch_no[x]], ord[x] +1), sx);
                    x = par[ch_no[x]];
                } else {
                    sy = op(segt.prod(ord[ch_no[y]], ord[y] +1), sy);
                    y = par[ch_no[y]];
                }
            }
            if (dep[x] > dep[y]) { swap(x, y); swap(sx, sy); }
            S u = segt.prod(ord[x], ord[y] +1);
            swap(sx.lmx, sx.rmx);
            cout << op(sx, op(u, sy)).mx << '\n';
        } else {
            int x, y, w; cin >> x >> y >> w;
            while (ch_no[x] != ch_no[y]) {
                if (ch_dep[x] > ch_dep[y]) swap(x, y);
                segt.apply(ord[ch_no[y]], ord[y] +1, w);
                y = par[ch_no[y]];
            }
            if (dep[x] > dep[y]) swap(x, y);
            segt.apply(ord[x], ord[y] +1, w);
        }
    }

    return 0;
}
