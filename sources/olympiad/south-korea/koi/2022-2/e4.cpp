/*
 * 한국정보올림피아드, KOI 2022 2차대회, 초등부 4. 빨강파랑
 * QOJ 23312
 *
 * lazy segment tree, sweep line
 * Date: 2026.11.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M, W, H; cin >> N >> M >> W >> H;

    struct event { int x, y, v; };
    vector<event> evt(N + M);
    vector<int> xs, ys;
    for (int i = 0; i < N + M; ++i) {
        auto& [x, y, v] = evt[i];
        cin >> x >> y;
        v = i < N? 1 : -1;
        xs.emplace_back(x - W);
        xs.emplace_back(x + 1);
        ys.emplace_back(y - H);
        ys.emplace_back(y + 1);
    }

    sort(evt.begin(), evt.end(), [] (const event& e1, const event& e2) {
        return e1.y < e2.y;
    });
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    auto enc = [&] (int x) -> int {
        return lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    };

    auto e = []() { return ii{INT_MIN, INT_MIN}; };
    auto Map = [](int f, ii x) { x.first += f; return x; };

    lazy_segment_tree<ii, ranges::max, e, int, Map, plus{}, integral_constant<int, 0>{}>
    segt([&]() {
        vector<ii> init;
        for (int i = 0; i < (int)xs.size(); ++i) init.emplace_back(0, -i);
        return init;
    }());

    int y_best = 0;
    ii ans = e();

    auto hp = evt.begin(), lp = evt.begin();
    for (int y_cur : ys) {
        while (hp != evt.end() && hp->y <= y_cur + H) {
            segt.apply(enc(hp->x - W), enc(hp->x + 1), hp->v);
            ++hp;
        }
        while (lp != evt.end() && lp->y < y_cur) {
            segt.apply(enc(lp->x - W), enc(lp->x + 1), -(lp->v));
            ++lp;
        }
        ii ret = segt.all_prod();
        if (ans < ret) { ans = ret; y_best = y_cur; }
    }
    hp = evt.begin(), lp = evt.begin();
    for (int y_cur : ys) {
        while (hp != evt.end() && hp->y <= y_cur + H) {
            segt.apply(enc(hp->x - W), enc(hp->x + 1), -(hp->v));
            ++hp;
        }
        while (lp != evt.end() && lp->y < y_cur) {
            segt.apply(enc(lp->x - W), enc(lp->x + 1), lp->v);
            ++lp;
        }
        ii ret = segt.all_prod();
        if (ans < ret) { ans = ret; y_best = y_cur; }
    }

    cout << ans.first << '\n';
    cout << xs[-ans.second] << ' ' << y_best;

    return 0;
}
