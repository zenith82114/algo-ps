/*
 * JOI 2016/2017 Spring Camp Day 2
 * C. Railway Trip
 * QOJ 365
 *
 * tree DP, LCA
 * Date: 2026.9.15
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4, MAXLGN = 17;

int h[MAXN];
int l[MAXLGN+1][MAXN], r[MAXLGN+1][MAXN];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k, q; cin >> n >> k >> q;
    for (int i = 1; i <= n; ++i) cin >> h[i];

    stack<int> st;
    l[0][1] = 1; st.push(1);
    for (int i = 2; i <= n; ++i) {
        while (h[i] > h[st.top()]) st.pop(); // h[1] == k
        l[0][i] = st.top();
        st.push(i);
    }
    while (!st.empty()) st.pop();
    r[0][n] = n; st.push(n);
    for (int i = n-1; i >= 1; --i) {
        while (h[i] > h[st.top()]) st.pop(); // h[n] == k
        r[0][i] = st.top();
        st.push(i);
    }

    for (int j = 0; j < MAXLGN; ++j)
    for (int i = 1; i <= n; ++i) {
        l[j+1][i] = min(l[j][l[j][i]], l[j][r[j][i]]);
        r[j+1][i] = max(r[j][l[j][i]], r[j][r[j][i]]);
    }

    while (q--) {
        int a, b; cin >> a >> b;
        if (a > b) swap(a, b);
        int ans = 0;

        int x = a, y = a;
        for (int j = MAXLGN; j >= 0; --j) {
            int nx = min(l[j][x], l[j][y]);
            int ny = max(r[j][x], r[j][y]);
            if (ny < b) {
                x = nx, y = ny;
                ans += (1<<j);
            }
        }
        int p = y;
        x = y = b;
        for (int j = MAXLGN; j >= 0; --j) {
            int nx = min(l[j][x], l[j][y]);
            int ny = max(r[j][x], r[j][y]);
            if (nx > p) {
                x = nx, y = ny;
                ans += (1<<j);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
