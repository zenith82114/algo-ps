/*
 * University of Ulm Local Contest 2003
 * H. Largest Rectangle in a Histogram
 * BOJ 1725
 *
 * stack
 * Date: 2022.9.22
 */

#include<bits/stdc++.h>
using namespace std;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> h(n); for (int& y : h) cin >> y;
    h.push_back(0); ++n;

    stack<ii> stk;
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        int x = i;
        while (!stk.empty() && stk.top().second > h[i]) {
            x = stk.top().first;
            ans = max(ans, (i - x) * stk.top().second);
            stk.pop();
        }
        stk.emplace(x, h[i]);
    }

    cout << ans;
    return 0;
}
