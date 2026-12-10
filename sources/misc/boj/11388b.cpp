/*
 * 제3회 kriiicon
 * ㄷ. 달리는 게임
 * BOJ 11388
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
    vector<int> a(n); for (int& x : a) cin >> x;

    ll ans = 0, acc = 0;
    for (int x : views::reverse(a)) {
        acc = max(0ll, acc + x);
        ans += acc;
    }
    cout << ans;
    return 0;
}
