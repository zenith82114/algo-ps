/*
 * USA Computing Olympiad, USACO 2016 December Contest, Platinum
 * 1. Lots of Triangles
 * QOJ 21195
 *
 * geometry
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using i64 = int64_t;
using vec = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<vec> P(N);
    for (auto& p : P) cin >> p;

    swap(P[0], *min_element(P.begin(), P.end()));
    sort(P.begin() +1, P.end(), [o = P[0]] (vec p, vec q) {
        return ccw(o, p, q) > 0;
    });

    vector<vector<int>> cnt(N, vector<int>(N));
    for (int i =   1; i < N; ++i)
    for (int j = i+1; j < N; ++j)
    for (int k =   0; k < N; ++k) {
        if (ccw(P[0], P[i], P[k]) > 0 && ccw(P[i], P[j], P[k]) > 0 && ccw(P[j], P[0], P[k]) > 0)
            cnt[i][j]++;
    }

    vector<int> ans(N-2);
    for (int i =   0; i < N; ++i)
    for (int j = i+1; j < N; ++j)
    for (int k = j+1; k < N; ++k) {
        if (ccw(P[i], P[j], P[k]) > 0)
            ans[cnt[i][j] + cnt[j][k] - cnt[i][k]]++;
        else
            ans[cnt[i][k] - cnt[i][j] - cnt[j][k] - 1]++;
    }

    for (int& a : ans) cout << a << '\n';
    return 0;
}
