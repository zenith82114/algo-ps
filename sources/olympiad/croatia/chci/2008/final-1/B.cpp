/*
 * Croatian Highschool Competitions in Informatics, 2008, Final Exam #1 B. PUTEVI
 * BOJ 1289 - tree DP
 * Date: 2023.5.23
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using mint = modint<int(1e9)+7>;

array<vector<pair<int, mint> >, 100'001> adj;
array<pair<mint, mint>, 100'001> memo;

void dfs(int px, int x) {
    auto& [fx, gx] = memo[x]; fx = 0; gx = 0;
    mint t;
    for (const auto& [y, w] : adj[x]) if (y != px) {
        dfs(x, y);
        auto wfy1 = w * (memo[y].first + 1);
        fx += wfy1;
        gx += t * wfy1;
        t += wfy1;
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0);

    int N; cin >> N;
    for (int i = 1; i < N; ++i) {
        int x, y; mint w; cin >> x >> y >> w;
        adj[x].emplace_back(y, w);
        adj[y].emplace_back(x, w);
    }
    dfs(0, 1);
    mint ans;
    for (int i = 1; i <= N; ++i) { auto& [f, g] = memo[i]; ans += f + g; }
    cout << ans;
    return 0;
}
