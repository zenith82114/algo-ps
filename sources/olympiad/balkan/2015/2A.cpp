/*
 * Balkan Olympiad in Informatics, BOI 2015 Day 2
 * A. CLARKSON
 * BOJ 11555
 *
 * suffix/LCP arrays, binary search
 * Date: 2026.12.20
 */

#include<bits/stdc++.h>
#include"library/string.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s, t; cin >> s >> t;
    string u = s + '#' + t;
    int sz = u.size();
    auto sa = suffix_array(u);
    vector<int> isa(sz);
    for (int i = 0; i < sz; ++i) isa[sa[i]] = i;
    auto lcp = lcp_array(u, sa, isa);

    int n = s.size();
    vector<int> L(n);   // L[i] = max {l: s[i, i + l) in t}
    {
        vector<int> L1(n), L2(n);
        int x = INT_MAX;
        for (int i = 1; i < sz; ++i) {
            x = min(x, lcp[i]);
            if (sa[i] < n) L1[sa[i]] = x;
            else x = INT_MAX;
        }
        x = INT_MAX;
        for (int i = sz-2; i >= 0; --i) {
            x = min(x, lcp[i+1]);
            if (sa[i] < n) L2[sa[i]] = x;
            else x = INT_MAX;
        }
        for (int i = 0; i < n; ++i) L[i] = max(L1[i], L2[i]);
    }

    auto decide = [&](int k) {
        vector<int> psum(n+2); psum[n] = 1;
        for (int i = n-1; i >= 0; --i) {
            if (k <= L[i]) psum[i] = psum[i + k] > psum[i + L[i] + 1];
            psum[i] += psum[i+1];
        }
        return psum[0] > psum[1];
    };

    if (!decide(1)) { cout << -1; return 0; }
    int lo = 1, hi = n+1;
    while (lo+1 < hi) {
        int mid = (lo + hi)/2;
        (decide(mid) ? lo : hi) = mid;
    }
    cout << lo;
    return 0;
}
