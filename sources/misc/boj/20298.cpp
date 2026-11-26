/*
 * 서강대학교 2020 Sogang Programming Contest, Champion
 * H. 파인애플 피자
 * BOJ 20298
 *
 * KMP, segment tree
 * Date: 2024.1.6
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    vector<int> a(n), b(k);
    for (int& i : a) cin >> i;
    for (int& i : b) cin >> i;
    auto compress = [] (vector<int>& v) {
        auto w(v); sort(w.begin(), w.end());
        w.erase(unique(w.begin(), w.end()), w.end());
        for (int& x : v) {
            x = distance(w.begin(), lower_bound(w.begin(), w.end(), x));
        }
    };
    compress(a); compress(b);
    a.resize(2*n); copy_n(a.begin(), n, a.begin() + n);

    segment_tree<int, plus<int>{}, integral_constant<int, 0>{}> segt(n);
    vector<pair<int, int>> memo(k);
    vector<int> ff(k);

    auto ins = [&](int i) { segt.set(i, segt.get(i) + 1); };
    auto del = [&](int i) { segt.set(i, segt.get(i) - 1); };
    auto qry = [&](int i) {
        return make_pair(segt.prod(0, i), segt.get(i));
    };

    for (int i = 0; i < k; ++i) {
        memo[i] = qry(b[i]);
        ins(b[i]);
    }
    fill(segt.d.begin(), segt.d.end(), 0);
    for (int i = 1, j = 0; i < k; ++i) {
        while (j && memo[j] != qry(b[i])) {
            int nj = ff[j-1];
            for (; j > nj; --j) del(b[i-j]);
        }
        if (memo[j] == qry(b[i])) {
            ++j; ins(b[i]);
        }
        ff[i] = j;
    }

    int ans = 0;
    fill(segt.d.begin(), segt.d.end(), 0);
    for (int i = 0, j = 0; i < 2*n; ++i) {
        while (j && memo[j] != qry(a[i])) {
            int nj = ff[j-1];
            for (; j > nj; --j) del(a[i-j]);
        }
        if (memo[j] == qry(a[i])) {
            ++j; ins(a[i]);
        }
        if (j == k) {
            if (i >= n) ++ans;
            int nj = ff[k-1];
            for (; j > nj; --j) del(a[i+1-j]);
        }
    }

    cout << ans;
    return 0;
}
