/*
 * Petrozavodsk Programming Camp, Summer 2019, Day 4: Oleksandr Kulkov Contest 2
 * A. Square Root Partitioning
 * QOJ 8691
 *
 * modular hashing, quadratic residue, meet in the middle
 * Date: 2026.10.30
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

constexpr int MAXN = 36;
constexpr int MONTE_CARLO = 3;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

ll gen_prime() {
    // p == 3 (mod 4), and very likely < 2^59
    ll p = (rng() & (((ll)1<<59)-1)) | ((ll)1<<58) | 3;
    while (!miller_rabin(p)) p += 4;
    return p;
}

ll hash_mod(const string& s, ll p) {
    ll x = 0;
    for (char c : s) x = (x*10 + (c-'0')) % p;
    return x;
}

vector<ll> collect(const vector<ll>& a, int l, int r, ll p) {
    vector<ll> b { reduce_mod(-a[l], p), a[l] };
    for (int i = l+1; i < r; ++i) {
        vector<ll> nb;
        for (ll x : b) {
            nb.push_back(reduce_mod(x - a[i], p));
            nb.push_back(reduce_mod(x + a[i], p));
        }
        b.swap(nb);
    }
    return b;
}

ll solve(const vector<string>& s, ll p) {
    int n = s.size();
    vector<ll> a;
    for (int i = 0; i < n; ++i) {
        ll x = hash_mod(s[i], p);
        if (!x) return LLONG_MAX;
        a.push_back(pow_mod(x, (p+1)/4, p));
    }

    int m = n/2;
    vector<ll> b1 = collect(a, 0, m, p);
    vector<ll> b2 = collect(a, m, n, p);

    ll ans = 0;
    sort(begin(b2), end(b2));
    for (ll x : b1) {
        auto [lb, ub] = equal_range(begin(b2), end(b2), reduce_mod(-x, p));
        ans += distance(lb, ub);
    }
    return ans/2;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<string> s(n);
    for (auto& si : s) cin >> si;

    ll ans = LLONG_MAX;
    for (int mc = 0; mc < MONTE_CARLO; ++mc) {
        ll p = gen_prime();
        ll ans1 = solve(s, p);
        if (ans1 != LLONG_MAX) ans = min(ans, ans1); else --mc;
    }
    cout << ans;
    return 0;
}
