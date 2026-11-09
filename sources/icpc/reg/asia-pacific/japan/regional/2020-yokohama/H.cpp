/*
 * ICPC, Regionals, Asia Pacific, Japan, 2020 ICPC Asia Yokohama Regional Contest
 * H. LCM of GCDs
 * QOJ 2270
 *
 * number theory, segment tree
 * Date: 2026.11.7
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using S = array<ll, 3>;
S op(S l, S r) {
    S p;
    p[0] = gcd(l[0], r[0]);
    p[1] = gcd(gcd(l[1], r[1]), lcm(l[0], r[0]));
    p[2] = gcd(gcd(gcd(l[2], r[2]), lcm(l[0], r[1])), lcm(l[1], r[0]));
    return p;
}
S e() {
    S e; e.fill(0);
    return e;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    segment_tree<S, op, e> segt(n+1);
    for (int i = 1; i <= n; ++i) {
        S x = e(); cin >> x[0];
        segt.set(i, x);
    }

    while (m--) {
        char t; cin >> t;
        if (t == 'U') {
            int j; S x = e(); cin >> j >> x[0];
            segt.set(j, x);
        } else {
            int l, r, k; cin >> l >> r >> k;
            cout << segt.prod(l, r+1)[k] << '\n';
        }
    }

    return 0;
}
