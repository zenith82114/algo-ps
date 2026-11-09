/*
 * USA Computing Olympiad, USACO November 2008 Contest, Gold
 * 3. Light Switching
 * QOJ 22353
 *
 * lazy segment tree
 * Date: 2026.11.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;

    struct S { int len, sum; };
    auto op = [](S l, S r) { return S{l.len + r.len, l.sum + r.sum}; };
    auto e = []() { return S{1, 0}; };
    auto Map = [](bool f, S x) {
        if (f) x.sum = x.len - x.sum;
        return x;
    };
    auto Compose = [](bool f, bool g) { return f != g; };
    auto Id = []() { return false; };

    lazy_segment_tree<S, op, e, bool, Map, Compose, Id> segt(n+1);

    while (m--) {
        int q, s, e; cin >> q >> s >> e;
        if (q) cout << segt.prod(s, e+1).sum << '\n';
        else segt.apply(s, e+1, true);
    }

    return 0;
}
