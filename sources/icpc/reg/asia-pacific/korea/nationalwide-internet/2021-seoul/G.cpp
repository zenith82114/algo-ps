/*
 * ICPC, Regionals, Asia Pacific, Korea, Seoul Nationalwide Internet Competition 2021
 * G. Moving Logs
 * BOJ 23244
 *
 * sweep, BBST, DAG DP
 * Date: 2026.12.20
 */

#include<bits/stdc++.h>
#include"library/rational.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct segment {
    int x1, x2, y1, y2;

    rational eval(int y) const {
        if (y1 == y2) return min(x1, x2);
        return { x1*ll(y2 - y) + x2*ll(y - y1), y2 - y1 };
    }
};

struct compare {
    const vector<segment>& seg;
    const int& y_cmp;

    bool operator()(int i, int j) const {
        return seg[i].eval(y_cmp) < seg[j].eval(y_cmp);
    };
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<vector<int>> adj(n);
    {
        vector<segment> seg(n);
        vector<tuple<int,int,int>> ev;
        for (int i = 0; i < n; ++i) {
            auto& [x1, x2, y1, y2] = seg[i];
            cin >> x1 >> y1 >> x2 >> y2;
            if (y1 > y2) swap(x1, x2), swap(y1, y2);
            ev.emplace_back(y1, -1, i); // ins
            ev.emplace_back(y2, +1, i); // del
        }
        sort(ev.begin(), ev.end());

        int y_cmp = 0;
        set<int, compare> bbst(compare{std::move(seg), y_cmp});
        vector<decltype(bbst)::iterator> iter(n);

        for (auto [y, op, i] : ev) {
            y_cmp = y;
            if (op == -1) {
                auto it = bbst.insert(i).first;
                iter[i] = it;
                if (it != bbst.begin()) adj[i].push_back(*prev(it));
                if (next(it) != bbst.end()) adj[*next(it)].push_back(i);
            }
            else bbst.erase(iter[i]);
        }
    }

    vector<int> deg(n), dp(n, 1);
    for (int i = 0; i < n; ++i) for (int j : adj[i]) ++deg[j];
    queue<int> q;
    for (int i = 0; i < n; ++i) if (!deg[i]) q.push(i);
    while (!q.empty()) {
        int i = q.front(); q.pop();
        for (int j : adj[i]) {
            if (--deg[j] == 0) q.push(j);
            dp[j] = max(dp[j], 1 + dp[i]);
        }
    }
    cout << *max_element(dp.begin(), dp.end());
    return 0;
}
