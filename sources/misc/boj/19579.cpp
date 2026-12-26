/*
 * 신촌지역 대학생 프로그래밍 대회 동아리 연합 여름 대회 (SUAPC 2020) Div. 1
 * K. 물건 가져가기
 * BOJ 19579
 *
 * s-t min cut
 * Date: 2026.12.26
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<int> V(n+1);
    max_flow<int> mf(n + 2);
    for (int x = 1; x <= n; ++x) {
        cin >> V[x];
        if (V[x] > 0) mf.add_edge(0, x, V[x]);
        if (V[x] < 0) mf.add_edge(x, n+1, -V[x]);
    }
    while (m--) {
        int x, y; cin >> x >> y;
        mf.add_edge(x, y, 1e9);
    }
    mf.flow(0, n+1);
    auto mc = mf.min_cut(0);
    int cnt = 0;
    for (int x = 1; x <= n; ++x) cnt += mc[x];
    cout << cnt << '\n';
    for (int x = 1; x <= n; ++x) if (mc[x]) cout << x << ' ';
    return 0;
}
