/*
 * 수열과 쿼리 13
 * QOJ 18771
 *
 * lazy segment tree
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/segment_tree.hpp"
using namespace std;

using mint = modint<int(1e9)+7>;

struct S { mint sum; int len; };
S op(S x, S y) { return S{x.sum + y.sum, x.len + y.len}; };
S e() { return S{0, 0}; };
struct F { mint a, b; };
S Map(F f, S x) { return S{f.a*x.sum + f.b*x.len, x.len}; };
F Compose(F f, F g) { return F{f.a*g.a, f.a*g.b + f.b}; };
F Id() { return F{1, 0}; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<S> init(n);
    for (S& x : init) cin >> x.sum, x.len = 1;
    lazy_segment_tree<S, op, e, F, Map, Compose, Id> segt(init);

    int m; cin >> m;
    while (m--) {
        int op, i, j, v; cin >> op >> i >> j; --i;
        if (op < 4) cin >> v;

        switch(op) {
            case 1: segt.apply(i, j, F{1, v}); break;
            case 2: segt.apply(i, j, F{v, 0}); break;
            case 3: segt.apply(i, j, F{0, v}); break;
            case 4: cout << segt.prod(i, j).sum << '\n'; break;
            default: break;
        }
    }

    return 0;
}
