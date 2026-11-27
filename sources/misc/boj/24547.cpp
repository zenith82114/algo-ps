/*
 * 2022 신촌지역 대학생 프로그래밍 대회 동아리 연합 겨울 대회 (SUAPC 2022 Winter)
 * F. mod와 쿼리
 * BOJ 24547
 *
 * segment tree, harmonic lemma
 * Date: 2023.5.18
 */

#include<bits/stdc++.h>
#include"library/fenwick_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int CACHE_SIZE = 300;
constexpr int AMAX = 1e5;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> A(n);
    fenwick_tree<ll> fw_sum(AMAX+1);
    fenwick_tree<int> fw_cnt(AMAX+1);
    vector<ll> cache(CACHE_SIZE, 0);

    for (int& a : A) {
        cin >> a;
        fw_sum.add(a, a);
        fw_cnt.add(a, 1);
        for (int x = 1; x < CACHE_SIZE; ++x) cache[x] += a % x;
    }

    int q; cin >> q;
    while (q--) {
        int op; cin >> op;
        ll ans = 0;

        if (op == 1) {
            int x; cin >> x;
            if (x < CACHE_SIZE) ans = cache[x];
            else {
                for (int j = 0; j <= AMAX/x; ++j) {
                    int r = min((j+1)*x -1, AMAX);
                    ll s = fw_sum.sum(j*x, r);
                    ll c = fw_cnt.sum(j*x, r);
                    ans += s - c*j*x;
                }
            }
            cout << ans << '\n';
        }
        else if (op == 2) {
            int x; cin >> x;
            const int sqrtx = [](int x) {
                int l = 0, r = 320;
                while (l+1 < r) {
                    int mid = (l + r)/2;
                    (mid*mid < x ? l : r) = mid;
                };
                return r;
            } (x);

            ans = (ll)x * fw_cnt.sum(x+1, AMAX);
            for (int j = 1; j < sqrtx; ++j) {
                ll s = fw_sum.sum(x/(j+1) +1, x/j);
                ll c = fw_cnt.sum(x/(j+1) +1, x/j);
                ans += c*x - s*j;
            }
            for (int j = 1; j <= x/sqrtx; ++j) {
                ll c = fw_cnt.sum(j, j);
                ans += c*(x % j);
            }
            cout << ans << '\n';
        }
        else {
            int i, x; cin >> i >> x; --i;
            fw_sum.add(A[i], -A[i]); fw_sum.add(x, x);
            fw_cnt.add(A[i], -1); fw_cnt.add(x, 1);
            for (int y = 1; y < CACHE_SIZE; ++y) {
                cache[y] += (x % y) - (A[i] % y);
            }
            A[i] = x;
        }
    }

    return 0;
}
