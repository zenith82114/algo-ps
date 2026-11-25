/*
 * 경기과학고등학교 나는코더다 2016 송년대회
 * J. 비무장 지대
 * Woburn Challenge 2015-16 Round 3 - Senior Division
 * Lex Luthor's Landmines
 * BOJ 13988
 *
 * graph traversal with segment tree
 * Date: 2024.2.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;

    struct mine { int x, l, r, id; };
    vector<mine> mines(n);
    for (int i = 0; i < n; ++i) {
        auto& [x, l, r, id] = mines[i];
        cin >> x >> l >> r;
        l = x - l;
        r = x + r;
        id = i;
    }

    vector<int> L(n), R(n);
    {
        sort(mines.begin(), mines.end(), [] (const mine& a, const mine& b) {
            return a.l < b.l;
        });
        auto e_max = [](){ return ii(INT32_MIN, -1); };
        segment_tree<ii, ranges::max, e_max> segt([&]() {
            vector<ii> init(n);
            for (int i = 0; i < n; ++i) init[i] = ii(mines[i].r, i);
            return init;
        }());

        stack<int> stk;
        vector<char> vis(n);

        for (int i = 0; i < n; ++i) if (!vis[i]) {
            stk.push(i); vis[i] = 1;
            segt.set(i, e_max());
            L[mines[i].id] = mines[i].l;

            while (!stk.empty()) {
                int u = stk.top();
                int p = -1, q = n;
                while (p+1 < q) {
                    int mid = (p + q)>>1;
                    (mines[mid].l <= mines[u].x ? p : q) = mid;
                }
                auto [vr, v] = segt.prod(0, q);
                if (vr < mines[u].x) stk.pop();
                else {
                    stk.push(v); vis[v] = 1;
                    segt.set(v, e_max());
                    L[mines[v].id] = mines[i].l;
                }
            }
        }
    }{
        sort(mines.begin(), mines.end(), [] (const mine& a, const mine& b) {
            return a.r > b.r;
        });
        auto e_min = [](){ return ii(INT32_MAX, -1); };
        segment_tree<ii, ranges::min, e_min> segt([&]() {
            vector<ii> init(n);
            for (int i = 0; i < n; ++i) init[i] = ii(mines[i].l, i);
            return init;
        }());

        stack<int> stk;
        vector<char> vis(n);

        for (int i = 0; i < n; ++i) if (!vis[i]) {
            stk.push(i); vis[i] = 1;
            segt.set(i, e_min());
            R[mines[i].id] = mines[i].r;

            while (!stk.empty()) {
                int u = stk.top();
                int p = -1, q = n;
                while (p+1 < q) {
                    int mid = (p + q)>>1;
                    (mines[u].x <= mines[mid].r ? p : q) = mid;
                }
                auto [vl, v] = segt.prod(0, q);
                if (vl > mines[u].x) stk.pop();
                else {
                    stk.push(v); vis[v] = 1;
                    segt.set(v, e_min());
                    R[mines[v].id] = mines[i].r;
                }
            }
        }

    }

    vector<ii> evt;
    for (int i = 0; i < n; ++i) {
        evt.emplace_back(L[i], -1);
        evt.emplace_back(R[i], m);
    }
    for (int i = 0; i < m; ++i) {
        int x; cin >> x;
        evt.emplace_back(x, i);
    }
    sort(evt.begin(), evt.end());

    vector<int> ans(m);
    int cur = 0;
    for (auto [x, tag] : evt) {
        if (tag == -1) ++cur;
        else if (tag == m) --cur;
        else ans[tag] = cur;
    }
    for (int a : ans) cout << a << '\n';
    return 0;
}
