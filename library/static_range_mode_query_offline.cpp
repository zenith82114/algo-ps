#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct query { int id, l, r; };

struct counter {
    vector<int> freq, pos;
    vector<vector<int>> bkt;
    int mode_freq = 0;

    counter(int n, int m) : freq(m, 0), pos(m), bkt(n+1) {}

    void erase(int x) {
        auto& b = bkt[freq[x]];
        int y = b.back();
        b[pos[x]] = y; pos[y] = pos[x];
        b.pop_back();
    }
    void insert(int x) {
        auto& b = bkt[freq[x]];
        pos[x] = b.size();
        b.push_back(x);
    }

    void increase(int x) {
        if (freq[x]) erase(x);
        ++freq[x]; insert(x);
        mode_freq = max(mode_freq, freq[x]);
    }
    void decrease(int x) {
        erase(x);
        if (--freq[x]) insert(x);
        if (bkt[mode_freq].empty()) --mode_freq;
    }
    int mode() { return mode_freq ? bkt[mode_freq].back() : -1; }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    vector<int> sa(a);
    sort(begin(sa), end(sa));
    sa.erase(unique(begin(sa), end(sa)), end(sa));
    for (int& x : a) x = lower_bound(begin(sa), end(sa), x) - begin(sa);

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

    counter cnt(n, sa.size());
    vector<ii> ans(q);
    int l = 0, r = -1;

    for (const auto& [qid, ql, qr] : que) {
        while (ql < l) cnt.increase(a[--l]);
        while (r < qr) cnt.increase(a[++r]);
        while (l < ql) cnt.decrease(a[l++]);
        while (qr < r) cnt.decrease(a[r--]);
        ans[qid] = ii(sa[cnt.mode()], cnt.mode_freq);
    }

    for (auto& [m, mf] : ans) cout << m << ' ' << mf << '\n';
    return 0;
}
