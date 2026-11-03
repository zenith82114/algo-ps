/*
 * 수열과 쿼리 31
 * QOJ 18789
 *
 * splay tree
 * Date: 2026.11.3
 */

#include<bits/stdc++.h>
#include"library/splay_tree.hpp"
using namespace std;
using ii = pair<int, int>;

struct node : splay_node_base<node> {
    int lmx, rmx, mx;
    bool val, rev;

    node(bool v = false) : lmx(v), rmx(v), mx(v), val(v), rev(false) {}

    void update() {
        splay_node_base::update();
        if (l && r) {
            l->push(); r->push();
            lmx = l->lmx + (val && l->lmx == l->sz ? 1 + r->lmx : 0);
            rmx = r->rmx + (val && r->rmx == r->sz ? 1 + l->rmx : 0);
            mx = max(l->mx, r->mx);
            if (val) mx = max(mx, l->rmx + 1 + r->lmx);
        }
        else if (l) {
            l->push();
            lmx = l->lmx + (val && l->lmx == l->sz ? 1 : 0);
            rmx = val ? l->rmx + 1 : 0;
            mx = max(l->mx, rmx);
        }
        else if (r) {
            r->push();
            lmx = val ? r->lmx + 1 : 0;
            rmx = r->rmx + (val && r->rmx == r->sz ? 1 : 0);
            mx = max(r->mx, lmx);
        }
        else {
            lmx = rmx = mx = val;
        }
    }

    void push() {
        if (!rev) return;
        if (l) l->rev = !l->rev;
        if (r) r->rev = !r->rev;
        swap(l, r);
        swap(lmx, rmx);
        rev = false;
    }
};

struct splay_tree : splay_tree_base<node> {
    vector<node> nodes;

    splay_tree(const vector<bool>& a) {
        int n = a.size();
        nodes.reserve(n);
        init(n, [&](int i) { return &nodes.emplace_back(a[i]); });
    }

    void reverse(int l, int r) {
        node *x = range(l, r);
        if (x) x->rev = !x->rev;
    }

    int query(int l, int r) {
        node *x = range(l, r);
        return x ? x->mx : 0;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<bool> a(n);
    for (int i = 0; i < n; ++i) { int x; cin >> x; a[i] = x; }
    splay_tree T(a);

    int m; cin >> m;
    while (m--) {
        int op, l, r; cin >> op >> l >> r;
        if (op & 1) T.reverse(l-1, r);
        else cout << T.query(l-1, r) << '\n';
    }
    return 0;
}
