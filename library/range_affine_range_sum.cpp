#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<998244353>;

struct S { mint sum; int len; };
S op(S x, S y) { return S{x.sum + y.sum, x.len + y.len}; };
S e() { return S{0, 0}; };
struct F { mint a, b; };
S Map(F f, S x) { return S{f.a*x.sum + f.b*x.len, x.len}; };
F Compose(F f, F g) { return F{f.a*g.a, f.a*g.b + f.b}; };
F Id() { return F{1, 0}; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<S> a(n);
    for (S& x : a) cin >> x.sum, x.len = 1;
    lazy_segment_tree<S, op, e, F, Map, Compose, Id> segt(a);

    while (q--) {
        int t, l, r; mint b, c;
        cin >> t >> l >> r;
        switch (t) {
            case 0: {
                cin >> b >> c;
                segt.apply(l, r, F(b, c));
                break;
            }
            case 1: {
                cout << segt.prod(l, r).sum << '\n';
                break;
            }
            default:
                break;
        }
    }

    return 0;
}
