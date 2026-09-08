/*
 * 수열과 쿼리 19
 * QOJ 18777
 *
 * segment tree beats
 * Date: 2026.9.8
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

int floor_div(int a, int b) { return (a/b) - (a%b < 0); }

class lazy_seg_tree {
    static constexpr int INF = 2e9;
    struct node {
        i64 sum = 0;
        int mn = 0, mx = 0, tag_set = INF, tag_add = 0;
    };
    vector<node> ar;
    int N;

    void _apply_add(int i, int len, int x) {
        ar[i].sum += (i64)len * x;
        ar[i].mn += x;
        ar[i].mx += x;
        if (ar[i].tag_set != INF) ar[i].tag_set += x;
        else ar[i].tag_add += x;
    }

    void _apply_set(int i, int len, int x) {
        ar[i].sum = (i64)len * x;
        ar[i].mn = ar[i].mx = x;
        ar[i].tag_set = x;
        ar[i].tag_add = 0;
    }

    void _push(int i, int l, int r) {
        if (l == r) return;
        int m = (l+r)/2;

        if (ar[i].tag_add != 0) {
            assert(ar[i].tag_set == INF);
            _apply_add(2*i,   m+1-l, ar[i].tag_add);
            _apply_add(2*i+1, r-m,   ar[i].tag_add);
            ar[i].tag_add = 0;
        }
        if (ar[i].tag_set != INF) {
            assert(ar[i].tag_add == 0);
            _apply_set(2*i,   m+1-l, ar[i].tag_set);
            _apply_set(2*i+1, r-m,   ar[i].tag_set);
            ar[i].tag_set = INF;
        }
    }

    void _pull(int i) {
        ar[i].mn = min(ar[2*i].mn, ar[2*i+1].mn);
        ar[i].mx = max(ar[2*i].mx, ar[2*i+1].mx);
        ar[i].sum = ar[2*i].sum + ar[2*i+1].sum;
    }

    void _add_util(int i, int l, int r, int ql, int qr, int c) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            _apply_add(i, r-l+1, c);
            return;
        }

        int m = (l+r)/2;
        _push(i, l, r);
        _add_util(2*i,   l, m,   ql, qr, c);
        _add_util(2*i+1, m+1, r, ql, qr, c);
        _pull(i);
    }

    void _div_util(int i, int l, int r, int ql, int qr, int d) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            int qmn = floor_div(ar[i].mn, d);
            int qmx = floor_div(ar[i].mx, d);

            if (qmn == qmx) {
                _apply_set(i, r-l+1, qmn);
                return;
            }
            if (qmn - ar[i].mn == qmx - ar[i].mx) {
                _apply_add(i, r-l+1, qmn - ar[i].mn);
                return;
            }
        }

        int m = (l+r)/2;
        _push(i, l, r);
        _div_util(2*i,   l, m,   ql, qr, d);
        _div_util(2*i+1, m+1, r, ql, qr, d);
        _pull(i);
    }

    int _get_min_util(int i, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return INF;
        if (ql <= l && r <= qr) return ar[i].mn;

        int m = (l+r)/2;
        _push(i, l, r);
        return min(_get_min_util(2*i,   l, m,   ql, qr),
                   _get_min_util(2*i+1, m+1, r, ql, qr));
    }

    i64 _get_sum_util(int i, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return ar[i].sum;

        int m = (l+r)/2;
        _push(i, l, r);
        return _get_sum_util(2*i,   l, m,   ql, qr)
             + _get_sum_util(2*i+1, m+1, r, ql, qr);
    }

public:
    lazy_seg_tree(int sz) {
        N = 1; while (N < sz) N *= 2;
        ar.resize(2*N);
    }

    void add(int l, int r, int c) { _add_util(1, 0, N-1, l, r, c); }

    void div(int l, int r, int d) { _div_util(1, 0, N-1, l, r, d); }

    i64 get_min(int l, int r) { return _get_min_util(1, 0, N-1, l, r); }

    i64 get_sum(int l, int r) { return _get_sum_util(1, 0, N-1, l, r); }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    lazy_seg_tree segt(n);
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        segt.add(i, i, x);
    }
    while (q--) {
        int op; cin >> op;
        int l, r, c, d;
        switch(op) {
            case 1:
                cin >> l >> r >> c;
                segt.add(l, r, c);
                break;
            case 2:
                cin >> l >> r >> d;
                segt.div(l, r, d);
                break;
            case 3:
                cin >> l >> r;
                cout << segt.get_min(l, r) << '\n';
                break;
            case 4:
                cin >> l >> r;
                cout << segt.get_sum(l, r) << '\n';
        }
    }

    return 0;
}
