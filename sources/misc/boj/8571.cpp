/*
 * Junior Polish Olympiad in Informatics (JPOI) 2012, Stage 1
 * A. Apteka
 * BOJ 8571
 *
 * greedy
 * Date: 2026.12.10
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> c(n); for (int& x : c) cin >> x;
    int m = c.back();
    ll ans = 0;
    for (int x : views::reverse(c)) {
        m = min(m, x);
        ans += m;
    }
    cout << ans;
    return 0;
}
