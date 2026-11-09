/*
 * JOI 2016/2017 Spring Camp Day 1
 * B. Port Facility
 * QOJ 361
 *
 * segment tree, bipartite graph recognition
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;
const int MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> seq(2*n), L(n), R(n);
    for (int i = 0; i < n; ++i) {
        cin >> L[i] >> R[i];
        seq[--L[i]] = i;
        seq[--R[i]] = i;
    }

    auto e_max = [](){ return ii(INT32_MIN, -1); };
    auto e_min = [](){ return ii(INT32_MAX, -1); };
    segment_tree<ii, ranges::max, e_max> max_segt(2*n);
    segment_tree<ii, ranges::min, e_min> min_segt(2*n);

    for (int i = 0; i < n; ++i) {
        max_segt.set(L[i], ii(R[i], i));
        min_segt.set(R[i], ii(L[i], i));
    }

    stack<int> stk;
    vector<int> vis(n);
    int ans = 1;

    for (int i = 0; i < n; ++i) if (!vis[i]) {
        ans = (ans<<1)%MOD;

        stk.emplace(i); vis[i] = 1;
        max_segt.set(L[i], e_max());
        min_segt.set(R[i], e_min());

        while (!stk.empty()) {
            int x = stk.top();
            auto [yr, y] = max_segt.prod(L[x], R[x]+1);
            if (R[x] < yr) {
                stk.emplace(y); vis[y] = vis[x]^3;
                max_segt.set(L[y], e_max());
                min_segt.set(R[y], e_min());
                continue;
            }
            auto [zl, z] = min_segt.prod(L[x], R[x]+1);
            if (zl < L[x]) {
                stk.emplace(z); vis[z] = vis[x]^3;
                max_segt.set(L[z], e_max());
                min_segt.set(R[z], e_min());
                continue;
            }
            stk.pop();
        }
    }

    for (int x : seq) if (vis[x] & 1) {
        if (stk.empty() || stk.top() != x) stk.emplace(x);
        else stk.pop();
    }
    if (!stk.empty()) { cout << 0; return 0; }
    for (int x : seq) if (vis[x] & 2) {
        if (stk.empty() || stk.top() != x) stk.emplace(x);
        else stk.pop();
    }
    if (!stk.empty()) { cout << 0; return 0; }
    cout << ans;
    return 0;
}
