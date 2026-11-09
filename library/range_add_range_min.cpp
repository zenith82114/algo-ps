#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using S = ll;
S op(S x, S y) { return min(x, y); };
S e() { return std::numeric_limits<ll>::max() / 2; };
using F = ll;
S Map(F f, S x) { return op(f + x, e()); };
F Compose(F f, F g) { return f + g; };
F Id() { return 0; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<S> a(n); for (S& x : a) cin >> x;
    lazy_segment_tree<S, op, e, F, Map, Compose, Id> segt(a);

    while (q--) {
        int t, l, r; cin >> t >> l >> r;
        switch (t) {
            case 0: {
                F f; cin >> f;
                segt.apply(l, r, f);
                break;
            }
            case 1: {
                cout << segt.prod(l, r) << '\n';
                break;
            }
            default:
                break;
        }
    }

    return 0;
}
