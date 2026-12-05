/*
 * 2019 KAIST RUN Spring Contest
 * F. Eat Economically
 * BOJ 17169
 *
 * min cost flow, priority queue
 * Date: 2026.12.5
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> a(2*n), b(2*n);
    priority_queue<ii, vector<ii>, greater<>> UA, UB, AB, BA;
    for (int i = 0; i < 2*n; ++i) {
        cin >> a[i] >> b[i];
        UA.emplace(a[i], i);
        UB.emplace(b[i], i);
    }

    vector<char> used(2*n, 0);

    auto sync = [&]() {
        while (!UA.empty() && used[UA.top().second] != 0) UA.pop();
        while (!UB.empty() && used[UB.top().second] != 0) UB.pop();
        while (!AB.empty() && used[AB.top().second] != 1) AB.pop();
        while (!BA.empty() && used[BA.top().second] != 2) BA.pop();
    };

    ll ans = 0;
    for (int k = 0; k < n; ++k) {
        sync();

        int c0 = UA.top().first;
        int c1 = BA.empty() ? INT_MAX : UB.top().first + BA.top().first;
        if (c0 < c1) {
            int i = UA.top().second; UA.pop();
            used[i] = 1;
            ans += a[i];
            AB.emplace(b[i] - a[i], i);
        } else {
            int i = UB.top().second; UB.pop();
            int j = BA.top().second; BA.pop();
            used[i] = 2; used[j] = 1;
            ans += b[i] - b[j] + a[j];
            BA.emplace(a[i] - b[i], i);
            AB.emplace(b[j] - a[j], j);
        }

        sync();

        c0 = UB.top().first;
        c1 = AB.empty() ? INT_MAX : UA.top().first + AB.top().first;
        if (c0 < c1) {
            int i = UB.top().second; UB.pop();
            used[i] = 2;
            ans += b[i];
            BA.emplace(a[i] - b[i], i);
        } else {
            int i = UA.top().second; UA.pop();
            int j = AB.top().second; AB.pop();
            used[i] = 1; used[j] = 2;
            ans += a[i] - a[j] + b[j];
            AB.emplace(b[i] - a[i], i);
            BA.emplace(a[j] - b[j], j);
        }

        cout << ans << '\n';
    }

    return 0;
}
