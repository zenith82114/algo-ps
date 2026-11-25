/*
 * Lithuanian Olympiad in Informatics 2018/2019 Final Round
 * A. Potatoes and Fertilizers
 * BOJ 27345
 *
 * slope trick
 * Date: 2023.7.11
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    priority_queue<ll> pq;
    ll y0 = 0;
    ll x = 0;

    int n; cin >> n;
    while (n--) {
        int a, b; cin >> a >> b;
        x += a - b;
        y0 += abs(x);
        if (x < 0) pq.push(0);
        else { pq.push(x); pq.push(x); }
        pq.pop();
    }
    while (!pq.empty()) {
        y0 -= min(pq.top(), x);
        pq.pop();
    }
    cout << y0;
    return 0;
}
