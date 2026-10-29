/*
 * National Olympiad in Informatics (Singapore), NOI 2020
 * D. Arcade
 * QOJ 13916
 *
 * LIS
 * Date: 2026.10.30
 */

#include<bits/stdc++.h>
#include"library/lis.hpp"
using namespace std;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int m; cin >> m >> m;
    vector<ii> p(m);
    for (auto& [t, a] : p) cin >> t;
    for (auto& [t, a] : p) {
        cin >> a;
        int x = t + a, y = a - t;
        t = x, a = -y;
    }
    sort(p.begin(), p.end());

    vector<int> v;
    for (auto [x, y] : p) v.push_back(-y);
    cout << lis(v).size();
    return 0;
}
