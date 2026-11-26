/*
 * Polish Olympiad in Informatics, POI 2008/2009, Stage 2 Day 2
 * B. Ice Skates
 * BOJ 8177
 *
 * Hall's theorem, segment tree (maximum subarray sum monoid)
 * Date: 2024.8.18
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct S {
    ll sum, lmx, rmx, mx;
    S(ll v = 0) : sum(v), lmx(v), rmx(v), mx(v) {}
};
S op(S l, S r) {
    S s;
    s.sum = l.sum + r.sum;
    s.lmx = max(l.lmx, l.sum + r.lmx);
    s.rmx = max(r.rmx, r.sum + l.rmx);
    s.mx = max(max(l.mx, r.mx), l.rmx + r.lmx);
    return s;
}
S e() { return S(-1e9); }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, k, d; cin >> n >> m >> k >> d;

    segment_tree<S, op, e> segt(n - d + 1);
    for (int i = 0; i <= n - d; ++i) segt.set(i, S(-k));

    while (m--) {
        int r, x; cin >> r >> x;
        segt.set(r, S(segt.get(r).sum + x));
        cout << (segt.all_prod().mx <= (ll)d*k ? "TAK\n" : "NIE\n");
    }

    return 0;
}
