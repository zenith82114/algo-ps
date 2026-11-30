/*
 * GENIUSainta.com - oj.uz Contest GA9
 * 4. 전선 연결하기
 * BOJ 11915
 *
 * graph traversal with segment tree
 * Date: 2024.2.10
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> seq(2*n), L(n, -1), R(n);
    for (int i = 0; i < 2*n; ++i) {
        int& x = seq[i]; cin >> x; --x;
        (L[x] == -1 ? L[x] : R[x]) = i;
    }

    auto e_max = []() { return ii(INT_MIN, -1); };
    auto e_min = []() { return ii(INT_MAX, -1); };
    segment_tree<ii, ranges::max, e_max> max_segt(2*n);
    segment_tree<ii, ranges::min, e_min> min_segt(2*n);

    for (int i = 0; i < n; ++i) {
        max_segt.set(L[i], ii(R[i], i));
        min_segt.set(R[i], ii(L[i], i));
    }

    stack<int> stk;
    vector<int> vis(n);

    for (int i = 0; i < n; ++i) if (!vis[i]) {
        stk.push(i); vis[i] = 1;
        max_segt.set(L[i], e_max());
        min_segt.set(R[i], e_min());

        while (!stk.empty()) {
            int x = stk.top();
            auto [yr, y] = max_segt.prod(L[x], R[x]+1);
            if (R[x] < yr) {
                stk.push(y); vis[y] = vis[x]^3;
                max_segt.set(L[y], e_max());
                min_segt.set(R[y], e_min());
                continue;
            }
            auto [zl, z] = min_segt.prod(L[x], R[x]+1);
            if (zl < L[x]) {
                stk.push(z); vis[z] = vis[x]^3;
                max_segt.set(L[z], e_max());
                min_segt.set(R[z], e_min());
                continue;
            }
            stk.pop();
        }
    }

    for (int x : seq) if (vis[x] == 1) {
        if (stk.empty() || stk.top() != x) stk.push(x);
        else stk.pop();
    }
    if (!stk.empty()) { cout << "IMPOSSIBLE"; return 0; }
    for (int x : seq) if (vis[x] == 2) {
        if (stk.empty() || stk.top() != x) stk.push(x);
        else stk.pop();
    }
    if (!stk.empty()) { cout << "IMPOSSIBLE"; return 0; }

    for (int x : seq) {
        cout << (vis[x] & 1? '^' : 'v');
    }
    return 0;
}
