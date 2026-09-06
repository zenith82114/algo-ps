/*
 * Petrozavodsk Programming Camp, Summer 2016, Day 8: DPRK Contest
 * I. Intersection is Not Allowed!
 * QOJ 12929
 *
 * LGV lemma
 * Date: 2026.9.6
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

constexpr int MOD = 1e9+7;
constexpr int MAXN = 1e5, MAXK = 100;

struct mint {
    int val;
    mint(): val(0) {}
    mint(int v) {
        val = (-MOD <= v && v < MOD)? v : v % MOD;
        if (val < 0) val += MOD;
    }
    mint(const mint& x): val(x.val) {}

    friend istream& operator>>(istream& is, mint& x) {
        int v; is >> v; x = mint(v); return is;
    }
    friend ostream& operator<<(ostream& os, const mint& x) {
        return os << x.val;
    }
    mint operator-() const { return mint(-val); }
    mint pow(int e) const {
        mint y(1), x(*this);
        for (; e; e >>= 1) { if (e&1) { y *= x; } x *= x; }
        return y;
    }
    mint inv() const { return pow(MOD - 2); }

    bool operator==(const mint& x) const { return val == x.val; }
    bool operator!=(const mint& x) const { return val != x.val; }
    bool operator!() const { return !val; }
    mint operator+(const mint& x) const { return mint(*this) += x; }
    mint& operator+=(const mint& x) {
        if ((val += x.val) >= MOD) val -= MOD;
        return *this;
    }
    mint operator-(const mint& x) const { return mint(*this) -= x; }
    mint& operator-=(const mint& x) {
        if ((val -= x.val) < 0) val += MOD;
        return *this;
    }
    mint operator*(const mint& x) const { return mint(*this) *= x; }
    mint& operator*=(const mint& x) {
        val = (1ll * val * x.val) % MOD; return *this;
    }
    mint operator/(const mint& x) const { return mint(*this) /= x; }
    mint& operator/=(const mint& x) {
        return (*this) *= x.inv();
    }
};

mint fact[2*MAXN], M[MAXK][MAXK];
int a[MAXK], b[MAXK];

mint binom(int n, int r) {
    return fact[n] / (fact[r] * fact[n - r]);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    fact[0] = 1;
    for (int i = 1; i < 2*MAXN; ++i) fact[i] = fact[i-1] * i;

    int tc; cin >> tc;
    while (tc--) {
        int n, k; cin >> n >> k;
        for (int i = 0; i < k; ++i) cin >> a[i];
        for (int i = 0; i < k; ++i) cin >> b[i];

        for (int i = 0; i < k; ++i)
        for (int j = 0; j < k; ++j) {
            M[i][j] = (b[j] < a[i] ? 0 : binom(n-1 + b[j] - a[i], n-1));
        }

        mint ans(1);

        for (int c = 0; c < k; ++c) {
            int p = c;
            while (p < k && !M[p][c]) ++p;
            if (p == k) { ans = 0; break; }
            if (p != c) { swap(M[p], M[c]); ans = -ans; }

            mint d = M[c][c]; ans *= d;
            mint d_inv = d.inv();

            for (int r = c+1; r < k; ++r) if (M[r][c] != 0) {
                mint f = M[r][c] * d_inv;

                for (int j = c; j < k; ++j) M[r][j] -= f * M[c][j];
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
