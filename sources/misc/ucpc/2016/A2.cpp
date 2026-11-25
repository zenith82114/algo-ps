/*
 * UCPC 2016
 * A. 배열
 * BOJ 13159
 *
 * treap
 * Date: 2026.11.25
 */

#include<bits/stdc++.h>
#include"library/treap.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct node : treap_node_base<node> {
    node *p = nullptr;
    int val, val_min, val_max;
    ll sum;
    bool rev;

    node(int v = 0)
        : val(v), val_min(v), val_max(v), sum(v), rev(false) {}

    void update() {
        treap_node_base::update();
        val_min = val_max = sum = val;
        if (l) {
            l->p = this;
            val_min = min(val_min, l->val_min);
            val_max = max(val_max, l->val_max);
            sum += l->sum;
        }
        if (r) {
            r->p = this;
            val_min = min(val_min, r->val_min);
            val_max = max(val_max, r->val_max);
            sum += r->sum;
        }
    }

    void push() {
        if (!rev) return;
        if (l) l->rev = !l->rev;
        if (r) r->rev = !r->rev;
        swap(l, r);
        rev = false;
    }
};

struct treap : treap_base<node> {
    int n;
    vector<node> nodes;
    node *root;

    node* build(int n) {
        return treap_base::build(0, n, [&](int i) {
            nodes[i].val = i+1;
            return &nodes[i];
        });
    }

    treap(int n) : n(n), nodes(n), root(build(n)) {}

    void stat(int l, int r) {
        node *t, *u, *v;
        split(root, u, v, r);
        split(u, u, t, l);
        cout << t->val_min << ' ' << t->val_max << ' ' << t->sum << '\n';
        merge(u, u, t);
        merge(root, u, v);
        root->p = nullptr;
    }

    void reverse(int l, int r) {
        node *t, *u, *v;
        split(root, u, v, r);
        split(u, u, t, l);
        if (t) t->rev = !t->rev;
        merge(u, u, t);
        merge(root, u, v);
        root->p = nullptr;
    }

    void rotate(int l, int r, int x) {
        x %= (r - l);
        if (x == 0) return;
        if (x < 0) x += (r - l);
        node *t, *u, *v, *w;
        split(root, u, v, r);
        split(u, u, t, l);
        split(t, t, w, r - l - x);
        merge(t, w, t);
        merge(u, u, t);
        merge(root, u, v);
        root->p = nullptr;
    }

    int get(int i) {
        node *t, *u, *v;
        split(root, u, v, i+1);
        split(u, u, t, i);
        int val = t->val;
        merge(u, u, t);
        merge(root, u, v);
        root->p = nullptr;
        return val;
    }

    int get_index(int v) {
        node *t = &nodes[v-1];
        vector<node*> path;
        for (node *u = t; u != root; u = u->p) path.push_back(u);
        path.push_back(root);
        std::reverse(path.begin(), path.end());
        for (node *u : path) u->push();

        int i = t->l ? t->l->sz : 0;
        for (node *u = t; u != root; u = u->p) {
            if (u == u->p->r) i += (u->p->l ? u->p->l->sz : 0) + 1;
        }
        return i;   // 0-based
    }

    void in_order() { in_order_recurse(root); }
    void in_order_recurse(node *t) {
        if (!t) return;
        t->push();
        in_order_recurse(t->l);
        if (t->val) cout << t->val << ' ';
        in_order_recurse(t->r);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    int l, r, i, x;
    treap T(n);

    while (q--) {
        int q; cin >> q;
        switch (q) {
            case 1:
                cin >> l >> r; --l;
                T.stat(l, r);
                T.reverse(l, r);
                break;
            case 2:
                cin >> l >> r >> x; --l;
                T.stat(l, r);
                T.rotate(l, r, x);
                break;
            case 3:
                cin >> i;
                cout << T.get(--i) << '\n';
                break;
            case 4:
                cin >> x;
                cout << 1 + T.get_index(x) << '\n';
                break;
        }
    }
    T.in_order();
    return 0;
}
