/*
 * 2018 서울대학교 프로그래밍 경시대회 Division 1
 * J. 미생물 키우기
 * BOJ 16127
 *
 * directed MST
 * Date: 2025.5.18
 */

#include<bits/stdc++.h>
#include"library/directed_mst.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    directed_mst_graph gph(n+1);
    vector<int> x(n+1), y(n+1);
    vector<vector<int>> z(n+1, vector<int>(n+1));

    for (int i = 1; i <= n; ++i) cin >> x[i];
    for (int i = 1; i <= n; ++i) {
        cin >> y[i];
        gph.add_edge(0, i, y[i]);
    }
    for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= n; ++j) {
        cin >> z[i][j];
        gph.add_edge(i, j, z[i][j]);
    }

    ll ans = 0;
    auto mst = gph.find_directed_mst(0);
    for (int i = 1; i <= n; ++i) {
        ans += mst[i].second;
        int m = y[i];
        for (int j = 1; j <= n; ++j) m = min(m, z[j][i]);
        ans += (ll)m * (x[i] - 1);
    }

    cout << ans;
    return 0;
}
