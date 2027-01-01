/*
 * UCPC 2021 Qualifier
 * E. 말뚝
 * BOJ 22355
 *
 * segment tree, binary search
 * Date: 2026.1.3
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXH = 1e5+4;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    vector<ll> H(n), A(n), B(n);
    for (int i = 0; i < n; ++i) cin >> H[i];
    for (int i = 0; i < n; ++i) cin >> A[i];
    for (int i = 0; i < n; ++i) cin >> B[i];

    dual_segment_tree
    <ll, ll, plus{}, plus{}, [] { return 0; }> segt0(MAXH, 0), segt1(MAXH, 0);

    auto add = [&](int i, int sign) {
        segt0.apply(0,    H[i], sign * B[i]*H[i]);
        segt0.apply(H[i], MAXH, sign * -A[i]*H[i]);
        segt1.apply(0,    H[i], sign * -B[i]);
        segt1.apply(H[i], MAXH, sign * A[i]);
    };

    auto calc = [&] {
        int lo = 0, hi = MAXH;
        while (lo+1 < hi) {
            int mid = (lo + hi)/2;
            // binary search on derivative == ternary search
            (segt1.get(mid) < 0 ? lo : hi) = mid;
        }
        return segt0.get(hi) + segt1.get(hi) * hi;
    };

    for (int i = 0; i < k; ++i) add(i, +1);
    ll ans = calc();
    for (int i = k; i < n; ++i) {
        add(i, +1); add(i - k, -1);
        ans = min(ans, calc());
    }
    cout << ans;
    return 0;
}
