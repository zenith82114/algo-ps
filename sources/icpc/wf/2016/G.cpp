/*
 * ICPC, World Finals, ACM-ICPC World Finals 2016
 * G. Oil
 * QOJ 4368
 *
 * rotating sweep line
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    struct event {
        point pnt;
        int seg_id;
        bool right;
        event(int x, int y, int i, int r): pnt(x, y), seg_id(i), right(r) {}
    };
    vector<event> ev0; ev0.reserve(2*N);
    vector<int> amt; amt.reserve(N);
    for (int i = 0; i < N; ++i) {
        int x0, x1, y; cin >> x0 >> x1 >> y;
        if (x0 > x1) swap(x0, x1);
        ev0.emplace_back(x0, y, i, false);
        ev0.emplace_back(x1, y, i, true);
        amt.emplace_back(x1 - x0);
    }

    ll ans = 0;
    for (const auto& ei : ev0) {
        point orig = ei.pnt;
        vector<event> ev;
        for (auto ej : ev0) {
            if (ej.pnt.y < orig.y) {
                ej.pnt = 2*orig - ej.pnt;
                ej.right = !ej.right;
                ev.emplace_back(ej);
            }
            else if (ej.pnt.y > orig.y)
                ev.emplace_back(ej);
        }

        sort(ev.begin(), ev.end(), [&orig] (const event& e1, const event& e2) {
            int c = ccw(orig, e1.pnt, e2.pnt);
            return c? c > 0 : e1.right && !e2.right;
        });

        ll sum = amt[ei.seg_id];
        ans = max(ans, sum);
        for (const auto& e : ev) {
            sum += e.right? amt[e.seg_id] : -amt[e.seg_id];
            ans = max(ans, sum);
        }
    }

    cout << ans << '\n';
    return 0;
}
