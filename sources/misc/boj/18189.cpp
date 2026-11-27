/*
 * 경기과학고등학교 나는코더다 2019 송년대회
 * E. 참 어려운 문제
 * BOJ 18189
 *
 * Euler tour, difference array
 * Date: 2023.5.8
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 2.5e5+4;

int tag[MAXN], par[MAXN];
vector<int> adj[MAXN], tpos[MAXN];
ii et[MAXN];
int clk = 0;

void dfs(int px, int x) {
    par[x] = px;
    et[x].first = clk;
    tpos[tag[x]].push_back(clk);
    ++clk;
    for (int y : adj[x]) if (y != px) dfs(x, y);
    et[x].second = clk;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int x = 1; x <= n; ++x) cin >> tag[x];
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        if (tag[x] == tag[y]) { cout << "0\n0\n0"; return 0; }
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    dfs(0, 1);

    auto f = [&](int x, int a) -> size_t {
        const auto& v = tpos[a];
        const auto& [l, r] = et[x];
        return lower_bound(v.begin(), v.end(), r) - lower_bound(v.begin(), v.end(), l);
    };

    vector<int> diff(n+1);

    for (int x = 1; x <= n; ++x) for (int y : adj[x]) {
        if (x == par[y] && f(y, tag[x]) > 0) {
            auto [l, r] = et[y];
            ++diff[0]; --diff[l]; ++diff[r];
        }
        else if (y == par[x] && tpos[tag[x]].size() > f(x, tag[x])) {
            auto [l, r] = et[x];
            ++diff[l]; --diff[r];
        }
    }
    partial_sum(diff.begin(), diff.end(), diff.begin());

    int p1 = 0; ll p2 = 0, p3 = 0;
    for (int x = 1; x <= n; ++x) if (!diff[et[x].first]) {
        ++p1, p2 += x, p3 += (ll)x*x;
    }
    cout << p1 << '\n' << p2 << '\n' << p3;
    return 0;
}
