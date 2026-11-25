/*
 * 2019 서울대학교 프로그래밍 경시대회 Division 1
 * D. 꽃집
 * BOJ 17439
 *
 * Aliens trick, monotone queue optimization
 * Date: 2023.2.18
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int n, k;
vector<ll> s;

pair<ll, int> solve(ll lmd, bool final) {
    vector<ll> dp(n+1);
    vector<int> cnt(n+1);
    deque<int> dq { 0 };
    int sz = 1;

    auto eval = [&](int i, int x) {
        return dp[i] + 2*(x - i)*(s[x] - s[i]);
    };

    auto cx = [&](int i, int j) {
        int l = j, r = n+1;
        while (l+1 < r) {
            int m = (l + r)>>1;
            (eval(i, m) < eval(j, m) ? l : r) = m;
        }
        return l;
    };

    for (int i = 1; i <= n; ++i) {
        while (sz > 1 && cx(dq[0], dq[1]) < i) {
            --sz, dq.pop_front();
        }

        int j = dq.front();
        dp[i] = eval(j, i) - 2*lmd - 1;
        if (final) ++dp[i];
        cnt[i] = cnt[j] + 1;

        while (sz > 1 && cx(dq[sz-2], dq[sz-1]) >= cx(dq[sz-1], i)) {
            --sz, dq.pop_back();
        }
        ++sz, dq.push_back(i);
    }

    return {dp[n], cnt[n]};
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> k;
    s.resize(n+1);
    for (int i = 1; i <= n; ++i) {
        cin >> s[i];
        s[i] += s[i-1];
    }

    ll lb = -1e14, ub = 0;
    while (lb+1 < ub) {
        ll lmd = (lb + ub)>>1;
        auto [f, c] = solve(lmd, false);
        (c < k ? lb : ub) = lmd;
    }

    auto [f, c] = solve(ub, true);
    cout << (f>>1) + ub * k;
    return 0;
}
