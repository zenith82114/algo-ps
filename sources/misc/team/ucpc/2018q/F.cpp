/*
 * UCPC 2018 Qualifier
 * F. 트리와 색깔
 * JUNGOL 3602
 *
 * Euler tour, segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
const int MAXN = 2e5 + 4, MAXC = MAXN;
const int MOD = 1e9 + 7;

vector<int> ctox[MAXC];
vector<int> tree[MAXN];
vector<int> que[MAXC];
pair<int, int> et[MAXN];

void dfs(int px, int x) {
    static int clk = 0;
    et[x].first = clk++;
    for (int y : tree[x]) if (y != px) dfs(x, y);
    et[x].second = clk;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, C; cin >> n >> m >> C;
    for (int x = 1; x <= n; ++x) {
        int c; cin >> c;
        ctox[c].push_back(x);
    }
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        tree[x].push_back(y);
        tree[y].push_back(x);
    }
    while (m--) {
        int x, c; cin >> x >> c;
        que[c].push_back(x);
    }

    dfs(0, 1);

    segment_tree<int, plus{}, integral_constant<int, 0>{}> segt(n);
    auto add = [&](int i) { segt.set(i, segt.get(i) + 1); };

    int ans = 0;
    for (int c = 1; c <= C; ++c) {
        for (int x : ctox[c]) add(et[x].first);
        for (int x : que[c]) ans = (ans + segt.prod(et[x].first, et[x].second)) % MOD;
    }
    cout << ans;
    return 0;
}
