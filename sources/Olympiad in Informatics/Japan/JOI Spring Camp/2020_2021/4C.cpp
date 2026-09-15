/*
 * JOI 2020/2021 Spring Camp Day 4
 * C. Worst Reporter 4
 * QOJ 3103
 *
 * tree DP, mergeable segment tree
 * Date: 2026.9.14
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
constexpr int MAXN = 2e5;

struct mergeable_seg_tree {
    struct node {
        int lc = 0, rc = 0;
        i64 sum = 0;
    };

    int n; // coords [0, n)
    vector<node> nd;

    mergeable_seg_tree(int n) : n(n) {
        nd.reserve(20*MAXN);  // prevent realloc (ref invalidation)
        nd.push_back(node{}); // node 0 = null
    }

    int new_node() {
        nd.push_back(node{});
        return nd.size()-1;
    }

    i64 get_sum(int i) const {
        return i ? nd[i].sum : 0;
    }

    void pull(int i) {
        nd[i].sum = get_sum(nd[i].lc) + get_sum(nd[i].rc);
    }

    void add(int &i, int x, i64 c, int l, int r) {
        if (!i) i = new_node();
        if (l == r) {
            nd[i].sum += c;
            return;
        }
        int m = (l+r)/2;
        if (x <= m)
            add(nd[i].lc, x, c, l, m);
        else
            add(nd[i].rc, x, c, m+1, r);
        pull(i);
    }

    void add(int &root, int x, i64 c) {
        add(root, x, c, 0, n-1);
    }

    int merge(int i, int j, int l, int r) {
        if (!i) return j;
        if (!j) return i;
        if (l == r) {
            nd[i].sum += nd[j].sum;
            return i;
        }
        int m = (l+r)/2;
        nd[i].lc = merge(nd[i].lc, nd[j].lc, l, m);
        nd[i].rc = merge(nd[i].rc, nd[j].rc, m+1, r);
        pull(i);
        return i;
    }

    int merge(int i, int j) {
        return merge(i, j, 0, n-1);
    }

    void erase_suffix(int &i, int x, i64 &c, int l, int r) {
        if (!i || c == 0 || x < l) return;
        if (r <= x && nd[i].sum <= c) {
            c -= nd[i].sum;
            i = 0;
            return;
        }
        if (l == r) {
            nd[i].sum -= c;
            c = 0;
            if (nd[i].sum == 0) i = 0;
            return;
        }

        int m = (l+r)/2;
        erase_suffix(nd[i].rc, x, c, m+1, r); // larger coords first
        erase_suffix(nd[i].lc, x, c, l, m);
        if (i) {
            pull(i);
            if (nd[i].sum == 0) i = 0;
        }
    }

    void erase_suffix(int &root, int x, i64 &c) {
        if (x < 0 || !root || c == 0) return;
        erase_suffix(root, x, c, 0, n-1);
    }

    void apply(int &root, int h, i64 c) {
        add(root, h, c);
        erase_suffix(root, h-1, c);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> A(n+1), H(n+1), C(n+1);
    for (int i = 1; i <= n; ++i) cin >> A[i] >> H[i] >> C[i];
    {
        vector<int> sH(begin(H)+1, end(H));
        sort(begin(sH), end(sH));
        sH.erase(unique(begin(sH), end(sH)), end(sH));
        for (int &h : H) h = lower_bound(begin(sH), end(sH), h) - begin(sH);
    }

    mergeable_seg_tree segt(n);
    vector<int> indeg(n+1), root(n+1);
    for (int i = 1; i <= n; ++i) {
        ++indeg[A[i]];
        root[i] = segt.new_node();
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int i = q.front(); q.pop();
        segt.apply(root[i], H[i], C[i]);
        root[A[i]] = segt.merge(root[A[i]], root[i]);
        root[i] = 0;
        if (--indeg[A[i]] == 0) q.push(A[i]);
    }

    i64 ans = accumulate(begin(C), end(C), (i64)0);
    for (int i = 1; i <= n; ++i) if (root[i]) {
        vector<int> cyc { i };
        for (int j = A[i]; j != i; j = A[j]) cyc.push_back(j);

        int r = 0;
        for (int j : cyc) {
            r = segt.merge(r, root[j]);
            root[j] = 0;
        }

        sort(begin(cyc), end(cyc), [&](int j, int k) { return H[j] < H[k]; });
        for (int j : cyc) segt.apply(r, H[j], C[j]);

        ans -= segt.get_sum(r);
    }

    cout << ans;
    return 0;
}
