/*
 * UCPC 2016
 * A. 배열
 * BOJ 13159
 *
 * splay tree
 * Date: 2022.3.14
 */

#include<bits/stdc++.h>
#include"library/splay_tree.hpp"
using namespace std;
using ll = long long;

struct node : splay_node_base<node> {
    int val, val_min, val_max;
    ll sum;
    bool rev;

    node(int v = 0)
        : val(v), val_min(v), val_max(v), sum(v), rev(false) {}

    void update() {
        splay_node_base::update();
        val_min = val_max = sum = val;
        if (l) {
            val_min = min(val_min, l->val_min);
            val_max = max(val_max, l->val_max);
            sum += l->sum;
        }
        if (r) {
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

struct splay_tree : splay_tree_base<node> {
    int n;
    vector<node> nodes;

    splay_tree(int n) : n(n) {
        nodes.reserve(n);
        for (int i = 0; i < n; ++i) nodes.emplace_back(i+1);
        init(n, [&](int i) { return &nodes[i]; });
    }

    void stat(int l, int r) {
        node *x = range(l, r);
        cout << x->val_min << ' ' << x->val_max << ' ' << x->sum << '\n';
    }

    void reverse(int l, int r) {
        node *x = range(l, r);
        if (x) x->rev = !x->rev;
    }

    void rotate(int l, int r, int x) {
        x %= (r - l);
        if (x == 0) return;
        if (x < 0) x += (r - l);
        reverse(l, r);
        reverse(l, l + x);
        reverse(l + x, r);
    }

    int get(int i) {
        return range(i, i+1)->val;
    }

    int get_index(int v) {
        node *x = &nodes[v-1];
        vector<node*> path;
        for (node *y = x; y; y = y->p) path.push_back(y);
        std::reverse(path.begin(), path.end());
        for (node *y : path) y->push();
        splay(x);
        return x->l->sz;    // include left dummy => 1-based
    }

    void in_order() { in_order_recurse(root); }
    void in_order_recurse(node *x) {
        if (!x) return;
        x->push();
        in_order_recurse(x->l);
        if (x->val) cout << x->val << ' ';
        in_order_recurse(x->r);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    int l, r, i, x;
    splay_tree T(n);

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
                cout << T.get_index(x) << '\n';
                break;
        }
    }
    T.in_order();
    return 0;
}
