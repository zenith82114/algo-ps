/*
 * ICPC, Regionals, Asia Pacific, Taiwan, Taiwan Online Programming Contest, TOPC 2015
 * G. Egg
 * JUNGOL 8401
 *
 * sweep line, segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;

enum EventType { LEFT_SIDE, POINT, RIGHT_SIDE };
struct event {
    EventType type;
    int x, y1, y2 = 0;
    bool operator<(const event& o) {
        return x != o.x ? x < o.x : type < o.type;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int TC; cin >> TC;
    while (TC--) {
        int N, M; cin >> N >> M;

        vector<event> evt;
        for (int i = 0; i < N; ++i) {
            int x, y; cin >> x >> y;
            evt.push_back({POINT, x, y});
        }
        for (int i = 0; i < M; ++i) {
            int x1, x2, y1, y2; cin >> x1 >> x2 >> y1 >> y2;
            evt.push_back({LEFT_SIDE, x1, y1, y2});
            evt.push_back({RIGHT_SIDE, x2, y1, y2});
        }
        sort(evt.begin(), evt.end());

        dual_segment_tree<int, int, plus{}, plus{}, integral_constant<int, 0>{}> segt(1<<17, 0);

        int ans = 0;
        for (const auto& e : evt) {
            switch (e.type) {
                case LEFT_SIDE: {
                    segt.apply(e.y1, e.y2+1, +1);
                    break;
                }
                case POINT: {
                    ans += segt.get(e.y1);
                    break;
                }
                case RIGHT_SIDE: {
                    segt.apply(e.y1, e.y2+1, -1);
                    break;
                }
                default: break;
            }
        }
        cout << ans << '\n';
    }

    return 0;
}
