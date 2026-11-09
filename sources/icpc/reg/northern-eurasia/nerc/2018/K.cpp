/*
 * ICPC, Regionals, Northern Eurasia, Northern Eurasia Finals 2018
 * K. King Kog's Reception
 * QOJ 5399
 *
 * segment tree
 * Date: 2026.11.11
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
constexpr int MAXT = 1e6+4;

struct S { ll tot, end; };
S op(S l, S r) {
    return S{l.tot + r.tot, max(r.end, l.end + r.tot)};
}
S e() { return S{0, 0}; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int q; cin >> q;
    vector<pair<int, int>> que(q+1);

    segment_tree<S, op, e> segt([]() {
        vector<S> init(MAXT);
        for (int t = 0; t < MAXT; ++t) init[t] = {0, t};
        return init;
    }());

    for (int j = 1; j <= q; ++j) {
        char op; cin >> op;
        if (op == '+') {
            auto& [t, d] = que[j]; cin >> t >> d;
            S s = segt.get(t);
            s.tot += d; s.end += d;
            segt.set(t, s);
        }
        else if (op == '-') {
            int k; cin >> k;
            const auto& [t, d] = que[k];
            S s = segt.get(t);
            s.tot -= d; s.end -= d;
            segt.set(t, s);
        }
        else {
            int t; cin >> t;
            cout << (segt.prod(0, t+1).end - t) << '\n';
        }
    }

    return 0;
}
