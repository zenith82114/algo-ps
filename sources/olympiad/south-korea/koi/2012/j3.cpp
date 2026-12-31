/*
 * 한국정보올림피아드, KOI 2012, 중등부 3. 원숭이
 * BOJ 2516
 *
 * ad hoc, greedy
 * Date: 2026.12.31
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;

vector<int> adj[MAXN];
int s[MAXN];
bitset<MAXN> inq;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    srand(time(0));

    int n; cin >> n;
    for (int x = 1; x <= n; ++x) {
        int d; cin >> d;
        while (d--) {
            int y; cin >> y;
            adj[x].push_back(y);
        }
        s[x] = rand()&1;
    }

    auto bad = [&](int x) {
        int c = 0;
        for (int y : adj[x]) c += (s[x] == s[y]);
        return c > 1;
    };

    queue<int> q;
    for (int x = 1; x <= n; ++x) if (bad(x)) q.push(x), inq.set(x);
    while (!q.empty()) {
        int x = q.front(); q.pop(); inq.reset(x);
        if (!bad(x)) continue;
        s[x] ^= 1;
        for (int y : adj[x]) if (bad(y) && !inq[y]) q.push(y), inq.set(y);
    }

    int m = accumulate(&s[1], &s[n+1], 0);
    cout << m;
    for (int x = 1; x <= n; ++x) if (s[x] == 1) cout << ' ' << x;
    cout << '\n';
    cout << n - m;
    for (int x = 1; x <= n; ++x) if (s[x] == 0) cout << ' ' << x;
    return 0;
}
