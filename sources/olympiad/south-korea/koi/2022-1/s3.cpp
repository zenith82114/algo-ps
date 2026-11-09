/*
 * 한국정보올림피아드, KOI 2022 1차대회, 고등부 3. 보급
 * QOJ 23322
 *
 * sweep line, segment tree, greedy
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    struct event { int x, y, a, b, id; };
    vector<event> evt(n);
    for (int i = 0; i < n; ++i) {
        auto& [x, y, a, b, id] = evt[i];
        cin >> x >> y >> a >> b; id = i;
    }

    sort(evt.begin(), evt.end(), [](const event& s1, const event& s2) { return s1.x < s2.x; });
    {
        segment_tree<int, ranges::max, numeric_limits<int>::min> segt_max(n+1);
        segment_tree<int, ranges::min, numeric_limits<int>::max> segt_min(n+1);

        for (int i = 0; i < n; ++i) {
            auto& [x, y, a, b, id] = evt[i];
            a = max(a, segt_max.prod(1, y) + 1);
            segt_max.set(y, a);
        }
        for (int i = n-1; i > -1; --i) {
            auto& [x, y, a, b, id] = evt[i];
            b = min(b, segt_min.prod(y+1, n+1) - 1);
            if (a > b) { cout << "NO\n"; return 0; }
            segt_min.set(y, b);
        }
    }

    sort(evt.begin(), evt.end(), [](const event& s1, const event& s2) { return s1.a < s2.a; });

    priority_queue<ii, vector<ii>, greater<>> pq;
    vector<int> ans(n);

    auto it = evt.begin();
    for (int k = 1; k <= n; ++k) {
        while (it != evt.end() && it->a <= k) {
            pq.emplace(it->b, it->id); ++it;
        }
        if (pq.empty() || pq.top().first < k) { cout << "NO\n"; return 0; }
        ans[pq.top().second] = k;
        pq.pop();
    }
    cout << "YES\n";
    for (int k : ans) cout << k << ' ';
    return 0;
}
