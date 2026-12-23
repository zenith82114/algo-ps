/*
 * 제2회 웰노운컵 Day 2
 * B. 제271회 웰노운컵
 * BOJ 16225
 *
 * greedy, priority queue
 * Date: 2026.12.23
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;

    vector<int> ord(n); iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) { return b[i] < b[j]; });
    priority_queue<int> pq;
    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        pq.push(a[ord[i]]);
        if (i%2 == 0) { ans += pq.top(); pq.pop(); }
    }
    cout << ans;
    return 0;
}
