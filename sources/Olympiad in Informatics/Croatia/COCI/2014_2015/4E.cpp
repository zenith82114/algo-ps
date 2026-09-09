/*
 * Croatian Open Competition in Informatics, COCI 2014/2015, Contest #4
 * E. SABOR
 * QOJ 16378
 *
 * ad-hoc, graph theory
 * Date: 2026.9.9
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
constexpr int MAXN = 2e5+4;

vector<int> gph[MAXN];
bitset<MAXN> clr;
int cnt[MAXN];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 0; i < 5; ++i) {
        int p; cin >> p;
        while (p--) {
            int x, y; cin >> x >> y;
            gph[x].push_back(y);
            gph[y].push_back(x);
        }
    }

    for (int x = 1; x <= n; ++x) cnt[x] = gph[x].size();

    queue<int> q;
    for (int x = 1; x <= n; ++x) if (cnt[x] > 2) q.push(x);
    while (!q.empty()) {
        int x = q.front(); q.pop();
        if (cnt[x] <= 2) continue;

        clr.flip(x);
        cnt[x] = (int)gph[x].size() - cnt[x];

        for (int y : gph[x]) {
            cnt[y] += (clr[x] == clr[y] ? 1 : -1);
            if (cnt[y] > 2) q.push(y);
        }
    }

    for (int x = 1; x <= n; ++x) cout << (clr[x] ? 'A' : 'B');
    return 0;
}
