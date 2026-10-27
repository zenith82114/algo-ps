#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<998244353>;

struct lazy_segment_tree {
    int n, lgn;
    vector<mint> tr, a, b;

    void _apply(int i, mint A, mint B) {
        tr[i] = A*tr[i] + B*(n >> __lg(i));
        if (i < n) {
            a[i] *= A;
            b[i] = A*b[i] + B;
        }
    }
    void _push(int i) {
        _apply(i<<1,   a[i], b[i]);
        _apply(i<<1|1, a[i], b[i]);
        a[i] = 1;
        b[i] = 0;
    }
    void _pull(int i) {
        tr[i] = tr[i<<1] + tr[i<<1|1];
    }

    lazy_segment_tree(const vector<mint>& x) {
        int sz = x.size();
        n = 1, lgn = 0;
        while (n < sz) n *= 2, ++lgn;

        tr.resize(2*n, 0);
        copy(begin(x), end(x), begin(tr) + n);
        for (int i = n-1; i > 0; --i) _pull(i);

        a.assign(n, 1);
        b.assign(n, 0);
    }

    void update(int i, int j, mint A, mint B) { // 0-index inclusive
        i |= n, j |= n;
        for (int k = lgn; k; --k) {
            if (    i>>k<<k !=   i) _push(i>>k);
            if ((j+1)>>k<<k != j+1) _push(j>>k);
        }
        for (int l = i, r = j; l <= r; l >>= 1, r >>= 1) {
            if ( l&1) _apply(l++, A, B);
            if (~r&1) _apply(r--, A, B);
        }
        for (int k = 1; k <= lgn; ++k) {
            if (    i>>k<<k !=   i) _pull(i>>k);
            if ((j+1)>>k<<k != j+1) _pull(j>>k);
        }
    }

    mint sum(int i, int j) { // 0-index inclusive
        i |= n, j |= n;
        for (int k = lgn; k; --k) {
            if (    i>>k<<k !=   i) _push(i>>k);
            if ((j+1)>>k<<k != j+1) _push(j>>k);
        }
        mint ans(0);
        for (int l = i, r = j; l <= r; l >>= 1, r >>= 1) {
            if ( l&1) ans += tr[l++];
            if (~r&1) ans += tr[r--];
        }
        return ans;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<mint> x(n); for (mint& xi : x) cin >> xi;
    lazy_segment_tree segt(x);

    while (q--) {
        int op, l, r; cin >> op >> l >> r;
        if (op == 0) {
            int a, b; cin >> a >> b;
            assert(a > 0);
            segt.update(l, r-1, a, b);     // x[i] <- a*x[i] + b
        }
        else {
            cout << segt.sum(l, r-1) << '\n';
        }
    }

    return 0;
}
