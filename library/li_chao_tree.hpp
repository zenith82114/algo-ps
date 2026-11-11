#pragma once
#include<algorithm>
#include<utility>
#include<vector>

// MAX = false: minimum query, MAX = true: maximum query.
template <bool MAX = false>
struct li_chao_tree {
    static constexpr long long INF = 3e18;
    static constexpr long long ID = MAX ? -INF : INF;

    struct line {
        long long y0, m;

        line(): y0(ID), m(0) {}
        line(long long y0, long long m): y0(y0), m(m) {}
        long long eval(long long x) const { return y0 + m*x; };
    };

    struct node {
        line f;
        long long s, e;
        int l = -1, r = -1;
        node(long long s, long long e): s(s), e(e) {}
    };
    std::vector<node> tr;

    li_chao_tree(long long x_min = -1e9, long long x_max = 1e9) {
        tr.emplace_back(x_min, x_max);
    }

    // Inserts a new line y = y0 + mx.
    void insert(long long y0, long long m) { line g(y0, m); insert(0, g); }

    // Returns the minimum (maximum if MAX) f(x) over all inserted lines f.
    long long query(long long x) const {
        long long ans = ID;

        for (int n = 0; n != -1;) {
            const auto& cur = tr[n];
            long long m = (cur.s + cur.e)>>1;   // negative-safe unlike /2
            long long y = cur.f.eval(x);
            if (better(y, ans)) ans = y;
            n = x <= m ? cur.l : cur.r;
        }
        return ans;
    }

private:
    static bool better(long long a, long long b) { return MAX ? a > b : a < b; }

    void insert(int n, line& g) {
        long long s = tr[n].s;
        long long e = tr[n].e;
        auto f1 = tr[n].f;
        auto f2 = g;

        if (better(f2.eval(s), f1.eval(s))) std::swap(f1, f2);
        if (!better(f2.eval(e), f1.eval(e))) {
            tr[n].f = f1;
            return;
        }

        long long m = (s + e)>>1;   // negative-safe unlike /2

        if (better(f1.eval(m), f2.eval(m))) {
            tr[n].f = f1;
            if (tr[n].r == -1) {
                tr[n].r = tr.size();
                tr.emplace_back(m+1, e);
            }
            insert(tr[n].r, f2);
        }
        else {
            tr[n].f = f2;
            if (tr[n].l == -1) {
                tr[n].l = tr.size();
                tr.emplace_back(s, m);
            }
            insert(tr[n].l, f1);
        }
    }
};
