/*
 * 2022 POSTECH Programming Contest
 * D. 가채점
 * BOJ 25546
 *
 * suffix array, binary search, Fenwick tree
 * Date: 2026.12.25
 */

#include<bits/stdc++.h>
#include"library/fenwick_tree.hpp"
#include"library/string.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; ll A; cin >> n >> m >> A;
    string s; cin >> s;
    reverse(s.begin(), s.end());
    auto sa = suffix_array(s);
    vector<int> isa(n);
    for (int i = 0; i < n; ++i) isa[sa[i]] = i;

    vector<int> B(m);
    vector<ii> loc(m);
    for (int j = 0; j < m; ++j) {
        int L; string t; cin >> L >> B[j] >> t;
        reverse(t.begin(), t.end());
        auto& [l, r] = loc[j];

        int lo = -1, hi = n;
        while (lo+1 < hi) {
            int mid = (lo + hi)/2;
            (s.substr(sa[mid], L) < t ? lo : hi) = mid;
        }
        l = hi;
        lo = l-1, hi = n;
        while (lo+1 < hi) {
            int mid = (lo + hi)/2;
            (s.substr(sa[mid], L) <= t ? lo : hi) = mid;
        }
        r = hi-1;
    }

    auto decide = [&](int k) {
        fenwick_tree<int> fw(n);
        for (int i = 0; i < k; ++i) fw.add(isa[n-1-i], 1);
        for (int j = 0; j < m; ++j) {
            auto [l, r] = loc[j];
            if (l > r) continue;
            ll c = fw.sum(l, r);
            if (c * B[j] >= A) return true;
        }
        return false;
    };

    if (!decide(n)) { cout << "Fail"; }
    else {
        int lo = 0, hi = n;
        while (lo+1 < hi) {
            int mid = (lo + hi)/2;
            (decide(mid) ? hi : lo) = mid;
        }
        cout << hi;
    }

    return 0;
}
