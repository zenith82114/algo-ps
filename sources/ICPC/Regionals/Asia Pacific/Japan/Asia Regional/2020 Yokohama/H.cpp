/*
 * ICPC, Regionals, Asia Pacific, Japan, 2020 ICPC Asia Yokohama Regional Contest
 * H. LCM of GCDs
 * QOJ 2270
 *
 * number theory, segment tree
 * Date: 2026.9.9
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

class seg_tree {
    struct node { i64 h[3] { 0, 0, 0 }; };
    vector<node> ar;
    int N;

    node _merge(const node& l, const node& r) {
        node p;
        p.h[0] = gcd(l.h[0], r.h[0]);
        p.h[1] = gcd(gcd(l.h[1], r.h[1]), lcm(l.h[0], r.h[0]));
        p.h[2] = gcd(gcd(gcd(l.h[2], r.h[2]), lcm(l.h[0], r.h[1])), lcm(l.h[1], r.h[0]));
        return p;
    }

public:
    seg_tree(int sz) {
        N = 1; while (N < sz) N *= 2;
        ar.resize(2*N);
    }

    void set(int i, int x) {
        ar[i |= N].h[0] = x;
        for (; i > 1; i >>= 1) ar[i/2] = _merge(ar[i], ar[i^1]);
    }

    i64 query(int l, int r, int k) {
        node ans;
        for (l |= N, r |= N; l <= r; l >>= 1, r >>= 1) {
            if ( l&1) ans = _merge(ar[l++], ans);
            if (~r&1) ans = _merge(ans, ar[r--]);
        }
        return ans.h[k];
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    seg_tree segt(n+1);
    for (int i = 1; i <= n; ++i) {
        int x; cin >> x;
        segt.set(i, x);
    }

    while (m--) {
        char op; cin >> op;
        if (op == 'U') {
            int j, x; cin >> j >> x;
            segt.set(j, x);
        } else {
            int l, r, k; cin >> l >> r >> k;
            cout << segt.query(l, r, k) << '\n';
        }
    }

    return 0;
}
