/*
 * Polish Olympiad in Informatics, POI 2009/2010, Stage 2 Day 0
 * A. Antisymmetry
 * BOJ 8189
 *
 * Manacher's
 * Date: 2026.12.12
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> a {0};
    {
        string s; cin >> s;
        for (char c : s) {
            a.push_back(c == '0' ? +1 : -1);
            a.push_back(0);
        }
    }
    int m = a.size();
    vector<int> rad(m, 0);
    ll ans = 0;
    for (int p = 0, i = 0; i < m; i += 2) {
        if (i < p + rad[p]) rad[i] = min(rad[2*p - i], p + rad[p] - i);
        while (0 <= i - rad[i] - 1 &&
               i + rad[i] + 1 < m &&
               a[i - rad[i] - 1] + a[i + rad[i] + 1] == 0) ++rad[i];
        if (p + rad[p] < i + rad[i]) p = i;
        ans += rad[i];
    }
    cout << ans/2;
    return 0;
}
