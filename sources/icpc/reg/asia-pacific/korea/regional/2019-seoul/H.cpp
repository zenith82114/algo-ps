/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Seoul 2019
 * H. Strike Zone
 * QOJ 10953
 *
 * segment tree (maximum subarray sum monoid), sweep line
 * Date: 2026.11.7
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;

struct S {
    int sum, lmx, rmx, mx;
    S(int v = 0) : sum(v), lmx(v), rmx(v), mx(v) {}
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

    struct point {
        int x, y; bool s;
        point(int x, int y, bool s): x(x), y(y), s(s) {}
    };
    vector<point> P;

    int N1; cin >> N1;
    while (N1--) {
        int x, y; cin >> x >> y;
        P.emplace_back(x, y, true);
    }
    int N2; cin >> N2;
    while (N2--) {
        int x, y; cin >> x >> y;
        P.emplace_back(x, y, false);
    }
    int N = P.size();

    sort(P.begin(), P.end(), [](const point& p1, const point& p2){
        return p1.y < p2.y;
    });
    int prev_y = P[0].y;
    P[0].y = 0;
    for (int i = 1; i < N; ++i) {
        int gt = prev_y < P[i].y;
        prev_y = P[i].y;
        P[i].y = P[i-1].y + gt;
    }

    sort(P.begin(), P.end(), [](const point& p1, const point& p2){
        return p1.x != p2.x ? p1.x < p2.x : p1.y < p2.y;
    });

    int c1, c2; cin >> c1 >> c2;
    int ans = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0 || P[i-1].x != P[i].x) {
            segment_tree<S, op, e> segt(N);

            for (int j = i; j < N; ++j) {
                int v = segt.get(P[j].y).mx + (P[j].s ? c1 : -c2);
                segt.set(P[j].y, S(v));
                if (j+1 == N || P[j].x != P[j+1].x)
                    ans = max(ans, segt.all_prod().mx);
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
