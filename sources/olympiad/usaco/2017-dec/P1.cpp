/*
 * USA Computing Olympiad, USACO 2017 December Contest
 * Platinum 1. Standing Out from the Herd
 * BOJ 15454
 *
 * suffix/LCP arrays
 * Date: 2026.12.21
 */

#include<bits/stdc++.h>
#include"library/string.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vector<int> s, id, len;
    int n; cin >> n;
    int msum = 0;
    for (int i = 0; i < n; ++i) {
        string t; cin >> t;
        int m = t.size();
        msum += m;
        for (int j = 0; j < m; ++j) {
            s.push_back(t[j]);
            id.push_back(i);
            len.push_back(m - j);
        }
        s.push_back(128 + i);
        id.push_back(-1);
        len.push_back(0);
    }

    auto sa = suffix_array(s);
    vector<int> isa(s.size());
    for (int i = 0; i < (int)s.size(); ++i) isa[sa[i]] = i;
    auto lcp = lcp_array(s, sa, isa);

    vector<ll> ans(n);
    int r = 0;
    for (int i = msum-1; i >= 0; --i) {
        if (id[sa[i]] != id[sa[i+1]]) r = lcp[i+1];
        else r = min(r, lcp[i+1]);
        ans[id[sa[i]]] += len[sa[i]] - max(lcp[i], r);
    }
    for (ll a : ans) cout << a << '\n';
    return 0;
}
