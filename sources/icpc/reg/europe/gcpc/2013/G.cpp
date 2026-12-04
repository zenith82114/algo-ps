/*
 * ICPC, Regionals, Europe, German Collegiate Programming Contest, GCPC 2013
 * G. Ringworld
 * BOJ 9208
 *
 * Hall's theorem, greedy
 * Date: 2026.12.3
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int m, n; cin >> m >> n;
        vector<ii> ev;
        for (int i = 0; i < n; ++i) {
            int l, r; cin >> l >> r;
            if (l > r) ev.emplace_back(l, m + r);
            else {
                ev.emplace_back(l, r);
                ev.emplace_back(m + l, m + r);
            }
        }
        if (m < n) { cout << "NO\n"; continue; }
        sort(ev.begin(), ev.end());

        priority_queue<int, vector<int>, greater<>> pq;
        size_t i = 0;
        int x = 0;
        bool ok = true;

        while (i < ev.size() || !pq.empty()) {
            if (pq.empty()) x = ev[i].first;

            for (; i < ev.size() && ev[i].first <= x; ++i) {
                pq.push(ev[i].second);
            }

            if (pq.top() < x) { ok = false; break; }
            pq.pop();
            ++x;
        }
        cout << (ok ? "YES\n" : "NO\n");
    }

    return 0;
}
