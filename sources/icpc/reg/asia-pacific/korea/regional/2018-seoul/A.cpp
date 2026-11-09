/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Seoul 2018
 * A. Circuits
 * QOJ 13085
 *
 * sweep line, lazy segment tree
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;

vector<int> from[2*MAXN];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<ii> v;
    for (int i = 0; i < n; ++i) {
        int yh, yl;
        cin >> yh >> yh >> yl >> yl;
        v.emplace_back(yl, 2*i);
        v.emplace_back(yh, 2*i + 1);
    }
    sort(v.begin(), v.end());

    lazy_segment_tree<int, ranges::max, integral_constant<int, 0>{},
                      int, plus{}, plus{}, integral_constant<int, 0>{}> segt(2*n);

    int y_pred = numeric_limits<int>::min();
    int m = -1;

    vector<int> expire(2*n + 1);
    {
        vector<int> memo(n);
        for (const auto& [y, id] : v) {
            if (y_pred < y) { y_pred = y; ++m; }
            if (id & 1) {
                int yl = memo[id/2];
                from[yl].push_back(m);
                ++expire[m+1];
                segt.apply(yl, m+1, 1);
            }
            else memo[id/2] = m;
        }
    }

    int ans = 0, cnt = 0;
    for (int i = 0; i <= m; ++i) {
        for (int j : from[i]) {
            ++cnt;
            segt.apply(i, j+1, -1);
        }
        cnt -= expire[i];
        ans = max(ans, cnt + segt.prod(i, m+1));
    }

    cout << ans;
    return 0;
}
