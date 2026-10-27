#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct lazy_segment_tree {
    int n, lgn;
    vector<ll> tr, lz;

    void _apply(int i, ll x) {
        tr[i] += x;
        if (i < n) lz[i] += x;
    }
    void _push(int i) {
        _apply(i<<1,   lz[i]);
        _apply(i<<1|1, lz[i]);
        lz[i] = 0;
    }
    void _pull(int i) {
        tr[i] = min(tr[i<<1], tr[i<<1|1]);
    }

    lazy_segment_tree(const vector<int>& a) {
        int sz = a.size();
        n = 1, lgn = 0;
        while (n < sz) n *= 2, ++lgn;

        tr.assign(2*n, 0);
        copy(begin(a), end(a), begin(tr) + n);
        for (int i = n-1; i > 0; --i) _pull(i);
        lz.assign(n, 0);
    }

    void add(int i, int j, int x) { // 0-index inclusive
        i |= n, j |= n;
        for (int k = lgn; k; --k) {
            if (    i>>k<<k !=   i) _push(i>>k);
            if ((j+1)>>k<<k != j+1) _push(j>>k);
        }
        for (int l = i, r = j; l <= r; l >>= 1, r >>= 1) {
            if ( l&1) _apply(l++, x);
            if (~r&1) _apply(r--, x);
        }
        for (int k = 1; k <= lgn; ++k) {
            if (    i>>k<<k !=   i) _pull(i>>k);
            if ((j+1)>>k<<k != j+1) _pull(j>>k);
        }
    }

    ll get_min(int i, int j) { // 0-index inclusive
        i |= n, j |= n;
        for (int k = lgn; k; --k) {
            if (    i>>k<<k !=   i) _push(i>>k);
            if ((j+1)>>k<<k != j+1) _push(j>>k);
        }
        ll ans = numeric_limits<ll>::max();
        for (int l = i, r = j; l <= r; l >>= 1, r >>= 1) {
            if ( l&1) ans = min(ans, tr[l++]);
            if (~r&1) ans = min(ans, tr[r--]);
        }
        return ans;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    lazy_segment_tree segt(a);

    while (q--) {
        int op, l, r; cin >> op >> l >> r; // 0-index [l, r)
        if (op == 0) {
            int x; cin >> x;
            segt.add(l, r-1, x);
        }
        else {
            cout << segt.get_min(l, r-1) << '\n';
        }
    }

    return 0;
}
