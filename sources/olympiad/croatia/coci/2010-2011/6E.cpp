/*
 * Croatian Open Competition in Informatics, COCI 2010/2011, Contest #6
 * E. STEP
 * QOJ 17010
 *
 * segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;

struct S {
    short le, re;
    int len, lmx, rmx, mx;
};
S op(S l, S r) {
    if (!l.len) return r;
    if (!r.len) return l;
    S s;
    s.le = l.le;
    s.re = r.re;
    s.len = l.len + r.len;
    if (l.re != r.le) {
        s.lmx = max(l.lmx, l.mx == l.len ? l.len + r.lmx : 0);
        s.rmx = max(r.rmx, r.mx == r.len ? l.rmx + r.len : 0);
        s.mx = max(max(l.mx, r.mx), l.rmx + r.lmx);
    }
    else {
        s.lmx = l.lmx;
        s.rmx = r.rmx;
        s.mx = max(l.mx, r.mx);
    }
    return s;
}
S e() { return S{0, 0, 0, 0, 0, 0}; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, Q; cin >> N >> Q;
    vector<S> init(N, S{0, 0, 1, 1, 1, 1});
    segment_tree<S, op, e> segt(init);

    while (Q--) {
        int i; cin >> i;
        S s = segt.get(--i);
        s.le = (s.re ^= 1);
        segt.set(i, s);
        cout << segt.all_prod().mx << '\n';
    }

    return 0;
}
