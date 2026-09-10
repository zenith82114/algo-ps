/*
 * Petrozavodsk Programming Camp, Summer 2019, Day 4: Oleksandr Kulkov Contest 2
 * A. Square Root Partitioning
 * QOJ 8691
 *
 * modular hashing, quadratic residue, meet in the middle
 * Date: 2026.9.10
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using u64 = uint64_t;
using ii = pair<int, int>;

constexpr int MAXN = 36;
constexpr int MONTE_CARLO = 3;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

u64 mul_mod(u64 a, u64 b, u64 n) {
    u64 r = 0;
    a %= n;
    b %= n;
    for (; b; b >>= 1) {
        if (b&1) {
            r += a;
            r = r >= n ? r - n : r;
        }
        a <<= 1;
        a = a >= n ? a - n : a;
    }
    return r;
}

u64 pow_mod(u64 a, u64 b, u64 n) {
    u64 r = 1;
    a %= n;
    for (; b; b >>= 1) {
        if (b&1) r = mul_mod(a, r, n);
        a = mul_mod(a, a, n);
    }
    return r;
}

bool maybe_prime(u64 n, u64 d, int s, u64 a) {
    u64 x = pow_mod(a, d, n);
    if (x == 1) return true;
    while (s--) {
        if (x == n-1) return true;
        x = mul_mod(x, x, n);
        if (x == 1) return false;
    }
    return false;
}

bool miller_rabin(u64 n) {
    u64 d = n-1;
    int s = 0;
    while (~d&1) d >>= 1, ++s;
    for (u64 a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n == a) return true;
        if (!maybe_prime(n, d, s, a)) return false;
    }
    return true;
}

u64 gen_prime() {
    // p == 3 (mod 4), and very likely < 2^60
    u64 p = (rng() & (((u64)1<<60)-1)) | ((u64)1<<59) | 3;
    while (!miller_rabin(p)) p += 4;
    return p;
}

u64 hash_mod(const string& s, u64 p) {
    u64 x = 0;
    for (char c : s) x = (x*10 + (c-'0')) % p;
    return x;
}

vector<u64> collect(const vector<u64>& a, int l, int r, u64 p) {
    vector<u64> b { (p - a[l]) % p, a[l] };
    for (int i = l+1; i < r; ++i) {
        vector<u64> nb;
        for (u64 x : b) {
            nb.push_back((x + p - a[i]) % p);
            nb.push_back((x + a[i]) % p);
        }
        b.swap(nb);
    }
    return b;
}

u64 solve(const vector<string>& s, u64 p) {
    int n = s.size();
    vector<u64> a;
    for (int i = 0; i < n; ++i) {
        u64 x = hash_mod(s[i], p);
        if (!x) return UINT64_MAX;
        a.push_back(pow_mod(x, (p+1)/4, p));
    }

    int m = n/2;
    vector<u64> b1 = collect(a, 0, m, p);
    vector<u64> b2 = collect(a, m, n, p);

    u64 ans = 0;
    sort(begin(b2), end(b2));
    for (u64 x : b1) {
        auto [lb, ub] = equal_range(begin(b2), end(b2), (p - x) % p);
        ans += distance(lb, ub);
    }
    return ans/2;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<string> s(n);
    for (auto& si : s) cin >> si;

    u64 ans = UINT64_MAX;
    for (int mc = 0; mc < MONTE_CARLO; ++mc) {
        u64 p = gen_prime();
        u64 ans1 = solve(s, p);
        if (ans1 != UINT64_MAX) ans = min(ans, ans1); else --mc;
    }
    cout << ans;
    return 0;
}
