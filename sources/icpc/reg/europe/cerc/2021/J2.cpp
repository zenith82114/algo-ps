/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CERC 2021
 * J. Repetitions
 * QOJ 3856
 *
 * Main-Lorentz, DnC
 * Date: 2026.9.25
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

constexpr int MAXN = 1<<21;

string s;
ii best[MAXN]; // (max len, minus leftmost pos)

vector<int> z_function(const string& s) {
    int n = s.size();
    vector<int> z(n);

    z[0] = n;
    for (int l = 0, r = 0, i = 1; i < n; ++i) {
        if (i < r) z[i] = min(z[i - l], r - i);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (r < i + z[i]) l = i, r = i + z[i];
    }
    return z;
}

int get_z(const vector<int>& z, int i) {
    if (i < 0 || i >= (int)z.size()) return 0;
    return z[i];
}

// Finds the best square contained in [l,r) and strictly crossing the border (m-1, m).
ii cross(int l, int m, int r) {
    int U = m - l;
    int V = r - m;
    int N = U + V;

    ii ans(0, -l);
    if (U == 0 || V == 0) return ans;

    string u = s.substr(l, U);
    string v = s.substr(m, V);
    string ru(u.rbegin(), u.rend());
    string rv(v.rbegin(), v.rend());

    auto z1 = z_function(ru);
    auto z2 = z_function(v + "$" + u);
    auto z3 = z_function(ru + "$" + rv);
    auto z4 = z_function(v);

    for (int k = 1; k <= U; ++k) {
        int a = get_z(z1, k);
        int b = get_z(z2, N - k + 1);
        int lo = max(1, k - b);
        int hi = min(k - 1, a);

        if (lo <= hi) ans = max(ans, ii(k, -(l + U - k - hi)));
    }

    for (int k = 1; k <= V; ++k) {
        int a = get_z(z3, N - k + 1);
        int b = get_z(z4, k);
        int lo = max(1, k - b);
        int hi = min(k, a);

        if (lo <= hi) ans = max(ans, ii(k, -(l + U - hi)));
    }

    return ans;
}

ii build(int i, int l, int r) {
    if (r - l == 1) return best[i] = ii(0, -l);
    int m = (l+r)/2;

    return best[i] = max({
        build(2*i,   l, m),
        build(2*i+1, m, r),
        cross(l, m, r)
    });
}

ii solve(int i, int l, int r, int a, int b) {
    // [a,b) is nonempty and contained in [l,r)

    if (a == l && b == r) return best[i];
    int m = (l+r)/2;

    if (b <= m) return solve(2*i,   l, m, a, b);
    if (a >= m) return solve(2*i+1, m, r, a, b);

    return max({
        solve(2*i,   l, m, a, m),
        solve(2*i+1, m, r, m, b),
        cross(a, m, b)
    });
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    cin >> s;

    build(1, 0, n);

    while (q--) {
        int a, b; cin >> a >> b;
        auto [len, pos] = solve(1, 0, n, a-1, b);
        cout << len << ' ' << (-pos+1) << '\n';
    }

    return 0;
}
