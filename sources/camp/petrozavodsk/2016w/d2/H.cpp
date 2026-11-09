/*
 * Petrozavodsk Programming Camp, Winter 2016, Day 2: Japanese Contest - Asian GP Warm-Up
 * H. Donut Decoration
 * ICPC Japanese Alumni Group, JAG Practice Contest for ACM-ICPC Asia Regional 2015
 * H. Donut Decoration
 *
 * QOJ 169
 * lazy segment tree
 * Date: 2026.11.7
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;

// { 1,  0}: init
// { a,  b}: tasks a~b done once each in order, 1 <= a <= b
// {-1, -1}: fail
struct S { int a, b; };
struct F { int a, b; };
S Map(F f, S x) {
    if (f.a == 0 && f.b == 0) return x;
    if (x.b + 1 == f.a) return {x.a, f.b};
    return {-1, -1};
}
F Compose(F f, F g) {
    if (f.a == 0 && f.b == 0) return g;
    if (g.a == 0 && g.b == 0) return f;
    if (g.b + 1 == f.a) return {g.a, f.b};
    return {-1, -1};
}
F Id() { return {0, 0}; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    dual_segment_tree<S, F, Map, Compose, Id> segt(n, S{1, 0});
    int q; cin >> q;
    while (q--) {
        int l, r, x; cin >> l >> r >> x;
        segt.apply(l-1, r, F{x, x});
    }

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        S x = segt.get(i);
        if (x.a == 1 && x.b == k) ++ans;
    }
    cout << ans;

    return 0;
}
