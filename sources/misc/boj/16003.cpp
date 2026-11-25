/*
 * 카카오 코드 페스티벌 2018
 * G. 자석 장난감
 * BOJ 16003
 *
 * chordal graph recognition; O(m sqrt(m))
 * Date: 2023.6.24
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n+1);
    while (m--) {
        int x, y; cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<int> deg(n+1);
    vector<ll> cnt(n+1);    // cnt[x] = #{(y, z): xy, xz are neighbors, yz are not}
    for (int x = 1; x <= n; ++x) {
        deg[x] = adj[x].size();
        cnt[x] = ((ll)deg[x] * (deg[x] - 1)) >> 1;
    }
    {
        vector<char> nbr(n+1, 0);
        for (int x = 1; x <= n; ++x) {
            for (int y : adj[x]) nbr[y] = 1;
            for (int y : adj[x]) if (ii(deg[y], y) < ii(deg[x], x)) {
                for (int z : adj[y]) if (nbr[z]) --cnt[z];
            }
            for (int y : adj[x]) nbr[y] = 0;
        }
    }

    queue<int> q;
    vector<char> vis(n+1);
    for (int x = 1; x <= n; ++x) if (!cnt[x]) {
        q.push(x); vis[x] = 1;
    }

    vector<int> ord;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        ord.push_back(x);
        for (int y : adj[x]) {
            cnt[y] += deg[x] - deg[y];
            --deg[y];
            if (!cnt[y] && !vis[y]) {
                q.push(y); vis[y] = 1;
            }
        }
    }

    if ((int)ord.size() == n) {
        cout << "1\n";
        for (int x : ord) cout << x << ' ';
    }
    else cout << "0\n";
    return 0;
}
