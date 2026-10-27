#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct query { int id, l, r; };

struct counter {
    vector<int> freq;
    int distinct;

    counter(int m) : freq(m, 0), distinct(0) {}

    void increase(int x) {
        if (freq[x]++ == 0) ++distinct;
    }
    void decrease(int x) {
        if (--freq[x] == 0) --distinct;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    // if (n == 0) {
    //     while (q--) cout << "0\n";
    //     return 0;
    // }
    vector<int> a(n); for (int& x : a) cin >> x;
    int m = -1;
    {
        vector<int> sa(a);
        sort(begin(sa), end(sa));
        sa.erase(unique(begin(sa), end(sa)), end(sa));
        m = sa.size();
        for (int& x : a) x = lower_bound(begin(sa), end(sa), x) - begin(sa);
    }

    vector<query> que(q);
    for (int j = 0; j < q; ++j) {
        que[j].id = j;
        cin >> que[j].l >> que[j].r;    // 0-index [l, r)
        --que[j].r;                     // 0-index [l, r]
    }

    const int blk = (int)sqrt(n);
    sort(begin(que), end(que), [&blk](const query &p, const query &q) {
        if (p.l/blk != q.l/blk) return p.l < q.l;
        return ((p.l/blk) & 1) ? (p.r > q.r) : (p.r < q.r);
    });

    counter cnt(m);
    vector<int> ans(q);
    int l = 0, r = -1;

    for (const auto& [qid, ql, qr] : que) if (ql <= qr) {
        while (ql < l) cnt.increase(a[--l]);
        while (r < qr) cnt.increase(a[++r]);
        while (l < ql) cnt.decrease(a[l++]);
        while (qr < r) cnt.decrease(a[r--]);
        ans[qid] = cnt.distinct;
    }

    for (int ansj : ans) cout << ansj << '\n';
    return 0;
}
