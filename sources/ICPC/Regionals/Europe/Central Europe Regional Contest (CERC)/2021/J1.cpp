/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CERC 2021
 * J. Repetitions
 * QOJ 3856
 *
 * run enumeration
 * Date: 2026.9.24
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

vector<int> suffix_array(const string& s) {
    const int n = s.size();

    vector<int> rnk(2*n), cnt(max(n+1, 128));
    for (int i = 0; i < n; ++i) cnt[s[i]] = 1;
    for (int i = 1; i < 128; ++i) cnt[i] += cnt[i-1];
    for (int i = 0; i < n; ++i) rnk[i] = cnt[s[i]];
    cnt.resize(n+1);

    vector<int> sa(n), tmp(n);

    for (int d = 1; d < n; d *= 2) {
        fill(begin(tmp), end(tmp), 0);

        fill(cnt.begin(), cnt.end(), 0);
        for (int i = 0; i < n; ++i) ++cnt[rnk[i+d]];
        for (int i = 1; i <= n; ++i) cnt[i] += cnt[i-1];
        for (int i = n-1; i >= 0; --i) tmp[--cnt[rnk[i+d]]] = i;

        fill(cnt.begin(), cnt.end(), 0);
        for (int i = 0; i < n; ++i) ++cnt[rnk[i]];
        for (int i = 1; i <= n; ++i) cnt[i] += cnt[i-1];
        for (int i = n-1; i >= 0; --i) sa[--cnt[rnk[tmp[i]]]] = tmp[i];

        vector<int> nrnk(2*n);
        nrnk[sa[0]] = 1;

        auto cmp = [&] (int a, int b) -> int {
            return rnk[a] < rnk[b] || (rnk[a] == rnk[b] && rnk[a+d] < rnk[b+d]);
        };

        for (int i = 1; i < n; ++i) nrnk[sa[i]] = nrnk[sa[i-1]] + cmp(sa[i-1], sa[i]);
        if (nrnk[sa[n-1]] == n) break;
        rnk.swap(nrnk);
    }

    return sa;
}

vector<int> lcp_array
(
    const string& s,
    const vector<int>& sa,
    const vector<int>& isa
) {
    int n = s.size();
    vector<int> lcp(n);
    for (int k = 0, i = 0; i < n; ++i) if (isa[i]) {
        int j = sa[isa[i] - 1];
        while (i+k < n && j+k < n && s[i+k] == s[j+k]) ++k;
        lcp[isa[i]] = k ? k-- : 0;
    }
    return lcp;
}

struct range_min_query {
    int n, lgn;
    vector<vector<int>> spt;

    range_min_query(const vector<int>& ar) {
        n = ar.size();
        lgn = 1; while ((1<<lgn) < n) ++lgn;
        spt.resize(lgn+1, vector<int>(n));
        spt[0] = ar;

        for (int i = 0; i < lgn; ++i)
        for (int j = 0; j + (1<<i) < n; ++j) {
            spt[i+1][j] = min(spt[i][j], spt[i][j + (1<<i)]);
        }
    }

    int query(int l, int r) {
        int d = r - l + 1;
        int i = lgn; while (~d & (1<<i)) --i;
        return min(spt[i][l], spt[i][r - (1<<i) + 1]);
    }
};

vector<tuple<int, int, int>> enumerate_runs(const string& s) {
    int n = s.size();

    auto sa = suffix_array(s);
    vector<int> isa(n);
    for (int i = 0; i < n; ++i) isa[sa[i]] = i;
    auto lcp = lcp_array(s, sa, isa);
    range_min_query rmq_lcp(lcp);

    auto lce = [&](int i, int j) -> int {
        if (i == j) return n - i;
        int x = isa[i], y = isa[j];
        if (x > y) swap(x, y);
        return rmq_lcp.query(x+1, y);
    };

    string s_rev(s); reverse(begin(s_rev), end(s_rev));
    auto sa_rev = suffix_array(s_rev);
    vector<int> isa_rev(n);
    for (int i = 0; i < n; ++i) isa_rev[sa_rev[i]] = i;
    auto lcp_rev = lcp_array(s_rev, sa_rev, isa_rev);
    range_min_query rmq_lcp_rev(lcp_rev);

    auto lcs = [&](int i, int j) -> int {
        if (i == j) return i+1;
        int x = isa_rev[n-1 - i], y = isa_rev[n-1 - j];
        if (x > y) swap(x, y);
        return rmq_lcp_rev.query(x+1, y);
    };

    vector<int> st, nxt(n);
    for (int i = n-1; i >= 0; --i) {
        while (!st.empty() && isa[i] <= isa[st.back()]) st.pop_back();
        nxt[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }

    string s_inv(s);
    for (char &c : s_inv) c = (char)(127 - c);
    auto sa_inv = suffix_array(s_inv);
    vector<int> isa_inv(n);
    for (int i = 0; i < n; ++i) isa_inv[sa_inv[i]] = i;

    vector<int> nxt_inv(n);
    st.clear();
    for (int i = n-1; i >= 0; --i) {
        while (!st.empty() && isa_inv[i] <= isa_inv[st.back()]) st.pop_back();
        nxt_inv[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }

    vector<tuple<int, int, int>> runs;

    for (int i = 0; i < n; ++i) if (nxt[i] < n) {
        int j = nxt[i];
        int p = j - i;
        int l = (i == 0 ? 0 : lcs(i-1, j-1));
        int r = lce(i, j);
        if (l + r >= p) runs.emplace_back(i - l, j + r-1, p);
    }
    for (int i = 0; i < n; ++i) if (nxt_inv[i] < n) {
        int j = nxt_inv[i];
        int p = j - i;
        int l = (i == 0 ? 0 : lcs(i-1, j-1));
        int r = lce(i, j);
        if (l + r >= p) runs.emplace_back(i - l, j + r-1, p);
    }

    sort(begin(runs), end(runs));
    runs.erase(unique(begin(runs), end(runs)), end(runs));
    return runs;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    string s; cin >> s;
    auto runs = enumerate_runs(s);

    while (q--) {
        int a, b; cin >> a >> b; --a; --b;

        ii ans(0, -a);
        for (const auto& [l, r, p] : runs) {
            int m = min(r, b) - max(l, a) + 1;
            if (m > 0) ans = max(ans, ii(p*(m/(2*p)), -max(l, a)));
        }

        cout << ans.first << ' ' << (-ans.second+1) << '\n';
    }

    return 0;
}
