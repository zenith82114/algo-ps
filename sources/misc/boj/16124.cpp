/*
 * 2018 서울대학교 프로그래밍 경시대회 Division 1
 * G. 나는 행복합니다
 * BOJ 16124
 *
 * lazy segment tree
 * Date: 2024.3.1
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using mint = modint<998244353>;

struct S { mint wgt[10] {}, pow10len = 1; };
S op(const S& l, const S& r) {
    S s;
    for (int d = 0; d < 10; ++d) {
        s.wgt[d] = l.wgt[d] * r.pow10len + r.wgt[d];
    }
    s.pow10len = l.pow10len * r.pow10len;
    return s;
}
S e() { return S(); }
using F = array<int, 10>;
S Map(const F& f, const S& s) {
    S t = e();
    for (int d = 0; d < 10; ++d) t.wgt[f[d]] += s.wgt[d];
    t.pow10len = s.pow10len;
    return t;
}
F Compose(const F& f, const F& g) {
    F h;
    for (int d = 0; d < 10; ++d) h[d] = f[g[d]];
    return h;
}
F Id() {
    F f;
    iota(f.begin(), f.end(), 0);
    return f;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s; cin >> s;
    int n = s.size();
    lazy_segment_tree<S, op, e, F, Map, Compose, Id> segt([&]() {
        vector<S> init(n);
        for (int i = 0; i < n; ++i) {
            init[i].wgt[s[i]-'0'] = 1;
            init[i].pow10len = 10;
        }
        return init;
    }());

    int q; cin >> q;
    while (q--) {
        int op, i, j; cin >> op >> i >> j; --i;
        if (op == 1) {
            int from, to; cin >> from >> to;
            F f = Id();
            f[from] = to;
            segt.apply(i, j, f);
        }
        else {
            S s = segt.prod(i, j);
            mint ans = 0;
            for (int d = 0; d < 10; ++d) ans += d * s.wgt[d];
            cout << ans << '\n';
        }
    }

    return 0;
}
