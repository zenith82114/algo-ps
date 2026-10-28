/*
 * 한국정보올림피아드, KOI 2012, 고등부
 * 4. 막대기
 * QOJ 23157
 *
 * 2-SAT
 * Date: 2026.10.27
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
#include"library/two_sat.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    two_sat sat(3*n);

    for (int i = 0; i < 3*n; i += 3) {
        sat.add_clause(i+1, i+2);
        sat.add_clause(i+2, i+3);
        sat.add_clause(i+3, i+1);
    }

    using segment = pair<vec2<int>, vec2<int>>;
    vector<segment> seg(1); // dummy index 0

    for (int i = 1; i <= 3*n; ++i) {
        segment s; cin >> s.first >> s.second;

        for (int j = 1; j < (int)seg.size(); ++j) {
            if (intersects(s.first, s.second, seg[j].first, seg[j].second)) {
                sat.add_clause(-i, -j);
            }
        }

        seg.push_back(s);
    }

    auto sol = sat.solve();
    if (sol.empty()) cout << -1;
    else {
        vector<int> ans;
        for (int i = 1; i <= 3*n; ++i) if (sol[i] == 0) ans.push_back(i);

        cout << ans.size() << '\n';
        for (int i : ans) cout << i << ' ';
    }

    return 0;
}
