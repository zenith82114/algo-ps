/*
 * 한국정보올림피아드, KOI 2014, 중등부 4. 금광
 * QOJ 23200
 *
 * segment tree (maximum subarray sum monoid), sweep line
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;

struct point { int x, y; ll val; };

struct S {
    ll sum, lmx, rmx, mx;
    S(ll v = 0) : sum(v), lmx(v), rmx(v), mx(v) {}
};
S op(S l, S r) {
    S s;
    s.sum = l.sum + r.sum;
    s.lmx = max(l.lmx, l.sum + r.lmx);
    s.rmx = max(r.rmx, r.sum + l.rmx);
    s.mx = max(max(l.mx, r.mx), l.rmx + r.lmx);
    return s;
}
S e() { return S(); }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<point> P(N);
    for (auto& p : P) cin >> p.x >> p.y >> p.val;

    {
        vector<int> sy;
        for (const auto& p : P) sy.push_back(p.y);
        sort(sy.begin(), sy.end());
        for (auto& p : P) p.y = lower_bound(sy.begin(), sy.end(), p.y) - sy.begin();
    }

    sort(P.begin(), P.end(), [](const point& lhs, const point& rhs){
        return lhs.x != rhs.x ? lhs.x < rhs.x : lhs.y < rhs.y;
    });

    ll ans = 0;

    for (int l = 0; l < N; ++l) {
        if (l == 0 || P[l-1].x != P[l].x) {
            segment_tree<S, op, e> segt(N);

            for (int r = l; r < N; ++r) {
                ll v = segt.get(P[r].y).sum;
                segt.set(P[r].y, S(v + P[r].val));

                if (r+1 == N || P[r].x != P[r+1].x) {
                    ans = max(ans, segt.all_prod().mx);
                }
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
