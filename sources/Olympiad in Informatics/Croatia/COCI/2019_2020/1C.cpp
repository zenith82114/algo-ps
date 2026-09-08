/*
 * Croatian Open Competition in Informatics, COCI 2019/2020, Contest #1
 * C. Džumbus
 * QOJ 13427
 *
 * tree DP
 * Date: 2026.9.7
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
constexpr int MAXN = 1024;
constexpr i64 INF = 1e18;

int n, m;
i64 D[MAXN];
vector<int> gph[MAXN];
bitset<MAXN> seen;
int sz[MAXN];
i64 f[MAXN][3][MAXN], pre[3][MAXN], cur[3][MAXN];

void dfs(int px, int x) {
    seen.set(x);
    sz[x] = 1;
    for (int y : gph[x]) if (y != px) { dfs(x, y); sz[x] += sz[y]; }
}

void set_min(i64& a, i64 b) { a = min(a, b); }

void dp(int px, int x) {
    for (int y : gph[x]) if (y != px) dp(x, y);

    fill_n(&cur[0][0], 3*MAXN, INF);
    cur[0][0] = 0;
    cur[1][1] = D[x];
    int psz = 1;

    for (int y : gph[x]) if (y != px) {
        const auto& fy = f[y];
        swap(pre, cur);
        fill_n(&cur[0][0], 3*MAXN, INF);

        for (int i = 0; i <= psz; ++i)
        for (int j = 0; j <= sz[y]; ++j) {
            set_min(cur[0][i+j], pre[0][i] + min(fy[0][j], fy[2][j]));
            set_min(cur[1][i+j], pre[1][i] + fy[0][j]);
            set_min(cur[2][i+j], pre[1][i] + min(fy[1][j], fy[2][j]));
            set_min(cur[2][i+j], pre[2][i] + min({ fy[0][j], fy[1][j], fy[2][j] }));
        }

        psz += sz[y];
    }

    memcpy(f[x], cur, sizeof cur);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> D[i];
    while (m--) {
        int x, y; cin >> x >> y;
        gph[x].push_back(y);
        gph[y].push_back(x);
    }

    for (int x = 1; x <= n; ++x) if (!seen[x]) {
        dfs(0, x);
        gph[0].push_back(x);
    }
    D[0] = INF;
    sz[0] = n+1;

    dp(-1, 0);

    auto& ans = f[0][0];
    for (int k = n-1; k >= 0; --k) ans[k] = min(ans[k], ans[k+1]);
    assert(ans[0] == 0 && ans[n+1] == INF);

    int q; cin >> q;
    while (q--) {
        i64 S; cin >> S;
        auto p = upper_bound(ans, ans + n+2, S) - 1;
        cout << (p - ans) << '\n';
    }

    return 0;
}
