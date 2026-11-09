/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CERC 2010
 * D. Defense Lines
 * QOJ 15993
 *
 * segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int TC; cin >> TC;
    while (TC--) {
        int N; cin >> N;
        vector<int> v(N); for (int& a : v) cin >> a;
        vector<int> s(N), e(N);
        e[0] = 1;
        for (int i = 1; i < N; ++i) {
            e[i] = v[i-1] < v[i]? e[i-1] + 1 : 1;
        }
        s[N-1] = 1;
        for (int i = N-2; i > -1; --i) {
            s[i] = v[i] < v[i+1]? s[i+1] + 1 : 1;
        }

        vector<int> ord(N); iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&] (int i, int j) {
            return v[i] != v[j]? v[i] < v[j] : i > j;
        });

        segment_tree<int, ranges::max, integral_constant<int, 0>{}> segt(N);

        int ans = 0;
        for (int j : ord) {
            ans = max(ans, segt.prod(0, j) + s[j]);
            segt.set(j, e[j]);
        }
        cout << ans << '\n';
    }

    return 0;
}
