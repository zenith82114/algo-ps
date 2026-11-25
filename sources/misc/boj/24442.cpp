/*
 * 수열 쪼개기
 * BOJ 24442
 *
 * Aliens trick, lazy segment tree
 * Date: 2024.3.31
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;

pair<ll, int> solve(const vector<int>& pre, ll lmd) {
    int n = pre.size() - 1;

    using S = pair<ll, int>;
    auto e = []() { return S(-1e18, -1); };
    auto Map = [](ll f, S x) { x.first += f; return x; };
    lazy_segment_tree<S, ranges::max, e, ll, Map, plus{}, integral_constant<ll, 0>{}>
    segt([&]() {
        vector<S> init(n+1);
        for (int i = 0; i <= n; ++i) init[i] = S(0, i);
        return init;
    }());

    vector<int> cnt(n+1);
    ll val = 0;

    for (int j = 1; j <= n; ++j) {
        segt.apply(pre[j], j, 2);
        auto [fi, i] = segt.prod(0, j);
        cnt[j] = cnt[i] + 1;
        val = fi - lmd;
        segt.apply(j, j+1, val);
    }
    return {val, cnt[n]};
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    vector<int> pre(n+1, 0);
    {
        vector<int> tmp(n+1, 0);
        for (int i = 1; i <= n; ++i) {
            int x; cin >> x;
            pre[i] = tmp[x];
            tmp[x] = i;
        }
    }

    ll lo = -1, hi = 2e5+4;
    while (lo+1 < hi) {
        ll mid = (lo + hi)>>1;
        int cnt = solve(pre, 2*mid + 1).second;
        (cnt > k ? lo : hi) = mid;
    }
    auto [val, cnt] = solve(pre, 2*hi);
    cout << (val/2 + hi*k);
    return 0;
}
