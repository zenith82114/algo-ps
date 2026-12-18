/*
 * 경희대학교 2025 봄 프로그래밍 경시대회 (KHSPC 2025)
 * M. 🍕😋🤮
 * BOJ 33949
 *
 * segment tree (maximum subarray sum monoid)
 * Date: 2026.12.18
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct S {
    ll sum=0, lmx=0, rmx=0, mx=0, lmn=0, rmn=0, mn=0;
};
S op(S l, S r) {
    S s;
    s.sum = l.sum + r.sum;
    s.lmx = max(l.lmx, l.sum + r.lmx);
    s.rmx = max(r.rmx, r.sum + l.rmx);
    s.mx = max(max(l.mx, r.mx), l.rmx + r.lmx);
    s.lmn = min(l.lmn, l.sum + r.lmn);
    s.rmn = min(r.rmn, r.sum + l.rmn);
    s.mn = min(min(l.mn, r.mn), l.rmn + r.lmn);
    return s;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    semigroup_segment_tree<S, op> segt(vector<optional<S>>(n, S{}));

    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int a, b; cin >> a >> b;
            S s = *segt.get(--a);
            s.sum += b;
            s.lmx = s.rmx = s.mx = s.sum;
            s.lmn = s.rmn = s.mn = s.sum;
            segt.set(a, s);
        } else {
            S s = *segt.all_prod();
            ll ans = (s.mx < 0 ? s.mx : max(s.mx, s.sum - s.mn));
            cout << ans << '\n';
        }
    }

    return 0;
}
