/*
 * The University of Chicago Invitational Programming Contest (UCIPC) 2013
 * B. Can of Worms
 * BOJ 7149
 *
 * graph traversal with segment tree
 * Date: 2026.2.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;

struct can { int x, l, r, id; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n;
    for (cin >> n; n; cin >> n) {
        vector<can> cans(n);
        for (int i = 0; i < n; ++i) {
            auto& [x, l, r, id] = cans[i];
            cin >> x >> r;
            l = x - r;
            r = x + r;
            id = i;
        }

        vector<int> CL(n), CR(n);
        stack<int> stk;
        vector<char> vis(n);
        {
            sort(cans.begin(), cans.end(), [](const can& a, const can& b) {
                return a.l < b.l;
            });
            auto e_max = [](){ return ii(INT32_MIN, -1); };
            segment_tree<ii, ranges::max, e_max> segt([&]() {
                vector<ii> init(n);
                for (int i = 0; i < n; ++i) init[i] = ii(cans[i].r, i);
                return init;
            }());

            for (int i = 0; i < n; ++i) if (!vis[i]) {
                stk.push(i); vis[i] = 1;
                segt.set(i, e_max());
                CL[cans[i].id] = cans[i].l;
                while (!stk.empty()) {
                    int u = stk.top();
                    int lo = 0, hi = n;
                    while (lo + 1 < hi) {
                        int mid = (lo + hi) / 2;
                        (cans[u].x >= cans[mid].l ? lo : hi) = mid;
                    }
                    auto [vr, v] = segt.prod(0, hi);
                    if (vr < cans[u].x) stk.pop();
                    else {
                        stk.push(v); vis[v] = 1;
                        segt.set(v, e_max());
                        CL[cans[v].id] = cans[i].l;
                    }
                }
            }
        }{
            sort(cans.begin(), cans.end(), [](const can& a, const can& b) {
                return a.r > b.r;
            });
            auto e_min = [](){ return ii(INT32_MAX, -1); };
            segment_tree<ii, ranges::min, e_min> segt([&]() {
                vector<ii> init(n);
                for (int i = 0; i < n; ++i) init[i] = ii(cans[i].l, i);
                return init;
            }());

            fill(vis.begin(), vis.end(), 0);

            for (int i = 0; i < n; ++i) if (!vis[i]) {
                stk.push(i); vis[i] = 1;
                segt.set(i, e_min());
                CR[cans[i].id] = cans[i].r;
                while (!stk.empty()) {
                    int u = stk.top();
                    int lo = 0, hi = n;
                    while (lo + 1 < hi) {
                        int mid = (lo + hi) / 2;
                        (cans[u].x <= cans[mid].r ? lo : hi) = mid;
                    }
                    auto [vl, v] = segt.prod(0, hi);
                    if (vl > cans[u].x) stk.pop();
                    else {
                        stk.push(v); vis[v] = 1;
                        segt.set(v, e_min());
                        CR[cans[v].id] = cans[i].r;
                    }
                }
            }
        }

        vector<int> xs(n);
        for (int i = 0; i < n; ++i) xs[i] = cans[i].x;
        sort(xs.begin(), xs.end());
        for (int i = 0; i < n; ++i) {
            cout << (upper_bound(xs.begin(), xs.end(), CR[i])
                - lower_bound(xs.begin(), xs.end(), CL[i])) << ' ';
        }
        cout << '\n';
    }
    return 0;
}
