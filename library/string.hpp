#pragma once
#include<algorithm>
#include<array>
#include<cassert>
#include<chrono>
#include<cstdint>
#include<queue>
#include<random>
#include<ranges>
#include<string>
#include<tuple>
#include<vector>
#include"static_rmq.hpp"

// Polynomial rolling hash with double hashing (mod 1e9+7 and 998244353).
// Bases are randomized once per run and shared by all instances,
// so hashes of substrings of different strings are comparable.
struct rabin_karp {
private:
    // Declared first: static member initializers below are not a complete-class context.
    static uint64_t random_base(uint64_t m) {
        static std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
        return std::uniform_int_distribution<uint64_t>(256, m - 1)(rng);
    }

public:
    static constexpr uint64_t M1 = 1'000'000'007, M2 = 998'244'353;
    inline static const uint64_t B1 = random_base(M1), B2 = random_base(M2);

    // h[i] = hash of s[0 .. i-1], p[i] = B^i
    std::vector<uint64_t> h1, h2, p1, p2;

    rabin_karp(const std::string& s) {
        int n = s.size();
        h1.assign(n+1, 0); h2.assign(n+1, 0);
        p1.assign(n+1, 1); p2.assign(n+1, 1);
        for (int i = 0; i < n; ++i) {
            uint64_t c = (unsigned char)s[i] + 1;
            h1[i+1] = (h1[i] * B1 + c) % M1;
            h2[i+1] = (h2[i] * B2 + c) % M2;
            p1[i+1] = p1[i] * B1 % M1;
            p2[i+1] = p2[i] * B2 % M2;
        }
    }

    // Hash of `s[l .. r-1]` `(0 <= l <= r <= |s|)`, both moduli packed into one 64-bit value.
    uint64_t get(int l, int r) const {
        uint64_t x = (h1[r] + M1 * M1 - h1[l] * p1[r-l]) % M1;
        uint64_t y = (h2[r] + M2 * M2 - h2[l] * p2[r-l]) % M2;
        return x << 32 | y;
    }
};

template <std::ranges::random_access_range S>
std::vector<int> failure_function(const S& p) {
    std::vector<int> ff(p.size(), 0);
    for (size_t j = 0, i = 1; i < p.size(); ++i) {
        while (j > 0 && p[i] != p[j]) j = ff[j-1];
        if (p[i] == p[j]) ++j;
        ff[i] = j;
    }
    return ff;
}

// Returns the starting (left) indices of occurrences of `p` in `t`.
// `ff` is the failure function of `p` (as computed via `failure_function`).
template <std::ranges::random_access_range S>
std::vector<int> kmp_search(const S& t, const S& p, const std::vector<int>& ff) {
    std::vector<int> occ;
    for (size_t j = 0, i = 0; i < t.size(); ++i) {
        while (j > 0 && t[i] != p[j]) j = ff[j-1];
        if (t[i] == p[j]) ++j;
        if (j == p.size()) {
            occ.push_back(i + 1 - p.size());
            j = ff[j-1];
        }
    }
    return occ;
}

// Hardcoded for lowercase letters.
struct aho_corasick_trie {
    std::vector<std::array<int, 26>> nxt;
    std::vector<int> chr, par, slink, dlink, pid;
    // dlink[x] = longest proper suffix of x (via slink) that ends a pattern, or 0 (root) if none

    aho_corasick_trie() { add_node(-1); }

    // `id` must be >= 0 and will be used in the results of `search`.
    // If the same pattern is added more than once, the first `id` is kept.
    int add_pattern(int id, const std::string& pattern) {
        assert(id >= 0);
        int x = 0;
        for (char ch : pattern) {
            int c = ch - 'a';
            if (nxt[x][c] == -1) {
                int y = nxt[x][c] = add_node(c);
                par[y] = x;
            }
            x = nxt[x][c];
        }
        if (pid[x] == -1) pid[x] = id;
        return x;
    }

    // Computes the suffix and dictionary links. Must be called after all patterns are added.
    void build() {
        std::queue<int> q;
        for (int y : nxt[0]) if (y != -1) {
            slink[y] = 0;
            q.push(y);
        }
        while (!q.empty()) {
            int x = q.front(); q.pop();
            for (int y : nxt[x]) if (y != -1) q.push(y);

            int u = par[x];
            while (u != 0 && slink[x] == -1) {
                u = slink[u];
                slink[x] = nxt[u][chr[x]];
            }
            if (slink[x] == -1) slink[x] = 0;
            dlink[x] = pid[slink[x]] != -1 ? slink[x] : dlink[slink[x]];
        }
    }

    // Returns the list of (right end of occurrence, pattern id).
    std::vector<std::pair<int, int>> search(const std::string& text) {
        std::vector<std::pair<int, int>> occ;

        int x = 0;
        for (int i = 0; i < (int)text.size(); ++i) {
            int c = text[i] - 'a';
            while (x > 0 && nxt[x][c] == -1) x = slink[x];
            if (nxt[x][c] != -1) x = nxt[x][c];

            for (int u = pid[x] != -1 ? x : dlink[x]; u > 0; u = dlink[u]) {
                occ.emplace_back(i, pid[u]);
            }
        }
        return occ;
    }

private:
    int add_node(int c) {
        std::array<int, 26> a; a.fill(-1);
        nxt.push_back(a);
        chr.push_back(c);
        par.push_back(-1);
        slink.push_back(-1);
        dlink.push_back(0);
        pid.push_back(-1);
        return nxt.size() - 1;
    }
};

// `z[i] (0 <= i < |s|)` is the length of longest common prefix of `s` and `s[i:]`.
template <std::ranges::random_access_range S>
std::vector<int> z_function(const S& s) {
    int n = s.size();
    std::vector<int> z(n);

    z[0] = n;
    for (int l = 0, r = 0, i = 1; i < n; ++i) {
        if (i < r) z[i] = std::min(z[i - l], r - i);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (r < i + z[i]) l = i, r = i + z[i];
    }
    return z;
}

// `rad[2*i] (1 <= i < |s|)` is the length of longest palindrome centered between `s[i-1]` and `s[i]`.
// `rad[2*i + 1] (0 <= i < |s|)` is likewise, centered at `s[i]`.
std::vector<int> manacher(const std::string& s) {
    for (char c : s) assert(c != '$');

    std::string t{'$'};
    for (char c : s) t.push_back(c), t.push_back('$');

    int m = t.size();
    std::vector<int> rad(m, 0);

    int p = 1;
    for (int i = 1; i < m; ++i) {
        if (i < p + rad[p]) rad[i] = std::min(rad[2*p - i], p + rad[p] - i);

        while (0 <= i - rad[i] - 1 && i + rad[i] + 1 < m
            && t[i - rad[i] - 1] == t[i + rad[i] + 1]) ++rad[i];

        if (p + rad[p] < i + rad[i]) p = i;
    }

    return rad;
}

// The `i`-th `(0 <= i < |s|)` lex-smallest suffix is the one starting at `sa[i]`.
template <std::ranges::random_access_range S>
std::vector<int> suffix_array(const S& s) {
    const int n = s.size();
    const int m = *max_element(s.begin(), s.end());

    std::vector<int> rnk(2*n), cnt(std::max(n+1, m+1));
    for (int i = 0; i < n; ++i) cnt[s[i]] = 1;
    for (int i = 1; i <= m; ++i) cnt[i] += cnt[i-1];
    for (int i = 0; i < n; ++i) rnk[i] = cnt[s[i]];
    cnt.resize(n+1);

    std::vector<int> sa(n), tmp(n);

    for (int d = 1; d < n; d *= 2) {
        std::fill(tmp.begin(), tmp.end(), 0);

        std::fill(cnt.begin(), cnt.end(), 0);
        for (int i = 0; i < n; ++i) ++cnt[rnk[i + d]];
        for (int i = 1; i <= n; ++i) cnt[i] += cnt[i-1];
        for (int i = n-1; i >= 0; --i) tmp[--cnt[rnk[i + d]]] = i;

        std::fill(cnt.begin(), cnt.end(), 0);
        for (int i = 0; i < n; ++i) ++cnt[rnk[i]];
        for (int i = 1; i <= n; ++i) cnt[i] += cnt[i-1];
        for (int i = n-1; i >= 0; --i) sa[--cnt[rnk[tmp[i]]]] = tmp[i];

        std::vector<int> nrnk(2*n);
        nrnk[sa[0]] = 1;

        auto cmp = [&] (int a, int b) -> int {
            return rnk[a] < rnk[b] || (rnk[a] == rnk[b] && rnk[a + d] < rnk[b + d]);
        };

        for (int i = 1; i < n; ++i) nrnk[sa[i]] = nrnk[sa[i-1]] + cmp(sa[i-1], sa[i]);
        if (nrnk[sa[n-1]] == n) break;
        rnk.swap(nrnk);
    }

    return sa;
}

// `lcp[i] (1 <= i < |s|)` is the length of longest common prefix between `(i-1)`-th and `i`-th lex-smallest suffixes.
template <std::ranges::random_access_range S>
std::vector<int> lcp_array(const S& s, const std::vector<int>& sa, const std::vector<int>& isa) {
    int n = s.size();
    std::vector<int> lcp(n);
    for (int k = 0, i = 0; i < n; ++i) if (isa[i]) {
        int j = sa[isa[i] - 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        lcp[isa[i]] = k ? k-- : 0;
    }
    return lcp;
}

template <int ALPHABET>
struct suffix_automaton {
    std::vector<std::array<int, ALPHABET>> nxt;
    std::vector<int> len, slink;
    int last;

    suffix_automaton() {
        add_node(0);
        last = 0;
    }

    // `0 <= c < ALPHABET`
    void append(int c) {
        int cur = add_node(len[last] + 1);
        int x = last;
        while (x != -1 && nxt[x][c] == -1) {
            nxt[x][c] = cur;
            x = slink[x];
        }
        if (x == -1) slink[cur] = 0;
        else {
            int y = nxt[x][c];
            if (len[y] == len[x] + 1) slink[cur] = y;
            else {
                int cy = add_node(len[x] + 1);
                nxt[cy] = nxt[y];
                slink[cy] = slink[y];
                slink[y] = slink[cur] = cy;
                while (x != -1 && nxt[x][c] == y) {
                    nxt[x][c] = cy;
                    x = slink[x];
                }
            }
        }
        last = cur;
    }

private:
    int add_node(int l) {
        nxt.emplace_back(); nxt.back().fill(-1);
        len.push_back(l);
        slink.push_back(-1);
        return nxt.size()-1;
    }
};

// Returns distinct runs `(p, l, r)` in lex order:
// `[l, r) (0 <= l < r <= |s|)` is a maximal open interval that has period `p` and `r - l >= 2p`.
std::vector<std::tuple<int, int, int>> enumerate_runs(const std::string& s) {
    int n = s.size();

    auto sa = suffix_array(s);
    std::vector<int> isa(n);
    for (int i = 0; i < n; ++i) isa[sa[i]] = i;
    auto lcp = lcp_array(s, sa, isa);
    static_rmq rmq_lcp(lcp);

    auto lce = [&](int i, int j) -> int {
        if (i == j) return n - i;
        int x = isa[i], y = isa[j];
        if (x > y) std::swap(x, y);
        return rmq_lcp.get(x+1, y);
    };

    std::string s_rev(s); std::reverse(s_rev.begin(), s_rev.end());
    auto sa_rev = suffix_array(s_rev);
    std::vector<int> isa_rev(n);
    for (int i = 0; i < n; ++i) isa_rev[sa_rev[i]] = i;
    auto lcp_rev = lcp_array(s_rev, sa_rev, isa_rev);
    static_rmq rmq_lcp_rev(lcp_rev);

    auto lcs = [&](int i, int j) -> int {
        if (i == j) return i+1;
        int x = isa_rev[n-1 - i], y = isa_rev[n-1 - j];
        if (x > y) std::swap(x, y);
        return rmq_lcp_rev.get(x+1, y);
    };

    std::vector<int> st, nxt(n);
    for (int i = n-1; i >= 0; --i) {
        while (!st.empty() && isa[i] <= isa[st.back()]) st.pop_back();
        nxt[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }

    std::string s_inv(s);
    for (char &c : s_inv) c = (char)(127 - c);
    auto sa_inv = suffix_array(s_inv);
    std::vector<int> isa_inv(n);
    for (int i = 0; i < n; ++i) isa_inv[sa_inv[i]] = i;

    std::vector<int> nxt_inv(n);
    st.clear();
    for (int i = n-1; i >= 0; --i) {
        while (!st.empty() && isa_inv[i] <= isa_inv[st.back()]) st.pop_back();
        nxt_inv[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }

    std::vector<std::tuple<int, int, int>> runs;

    for (int i = 0; i < n; ++i) if (nxt[i] < n) {
        int j = nxt[i];
        int p = j - i;
        int l = (i == 0 ? 0 : lcs(i-1, j-1));
        int r = lce(i, j);
        if (l + r >= p) runs.emplace_back(p, i - l, j + r);
    }
    for (int i = 0; i < n; ++i) if (nxt_inv[i] < n) {
        int j = nxt_inv[i];
        int p = j - i;
        int l = (i == 0 ? 0 : lcs(i-1, j-1));
        int r = lce(i, j);
        if (l + r >= p) runs.emplace_back(p, i - l, j + r);
    }

    std::sort(runs.begin(), runs.end());
    runs.erase(std::unique(runs.begin(), runs.end()), runs.end());
    return runs;
}

// Hardcoded for lowercase letters.
struct eertree {
    std::vector<std::array<int, 26>> nxt;
    std::vector<int> len, par, slink, last;
    // str(last[i]) = longest proper palindrome suffix of str(i), or empty string (EVEN root)

    eertree(const std::string& s) {
        nxt.reserve(s.size() + 2);
        len.reserve(s.size() + 2);
        par.reserve(s.size() + 2);
        slink.reserve(s.size() + 2);
        last.reserve(s.size());

        add_node(-1);   // index 0: the ODD root (length -1)
        add_node(0);    // index 1: the EVEN root (length 0)

        for (int i = 0; i < (int)s.size(); ++i) {
            int x = i == 0 ? 1 : last.back();
            while (i - len[x] - 1 < 0 || s[i - len[x] - 1] != s[i]) x = slink[x];

            int c = s[i] - 'a';

            if (nxt[x][c] == -1) {
                int y = add_node(len[x] + 2);
                nxt[x][c] = y;
                par[y] = x;

                if (len[y] == 1) slink[y] = 1;
                else {
                    int z = slink[x];
                    while (i - len[z] - 1 < 0 || s[i - len[z] - 1] != s[i]) z = slink[z];
                    slink[y] = nxt[z][c];
                }
            }
            last.push_back(nxt[x][c]);
        }
    }

private:
    int add_node(int l) {
        std::array<int, 26> a; a.fill(-1);
        nxt.push_back(a);
        len.push_back(l);
        par.push_back(-1);
        slink.push_back(0);
        return nxt.size() - 1;
    }
};

// Returns the boundaries of Lyndon factorization of `s`;
// each open interval `[b[i], b[i+1])` gives a Lyndon factor of `s`.
// Duval's O(n).
template <std::ranges::random_access_range S>
std::vector<int> lyndon_factorization(const S& s) {
    const int n = s.size();
    std::vector<int> b {0};

    int i = 0;
    while (i < n) {
        // Invariants:
        //      s[i .. j-1] = u^q + p   (u Lyndon, q >= 1, p proper prefix of u)
        //      s[i .. k-1] = u^(q-1) + p
        int j = i+1, k = i;
        for (; j < n && s[k] <= s[j]; ++j) {
            if (s[k] < s[j]) k = i; else ++k;
        }
        int len = j - k;
        for (; i <= k; i += len) b.push_back(i + len);
    }

    return b;
}
