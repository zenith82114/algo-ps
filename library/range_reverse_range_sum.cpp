#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct splay_tree {
    struct node {
        node *l, *r, *p;
        ll sum;
        int sz, val;
        bool rev;

        node(int v) : l(0), r(0), p(0), sum(v), sz(1), val(v), rev(false) {}

        void update() {
            sz = 1, sum = val;
            if (l) sz += l->sz, sum += l->sum;
            if (r) sz += r->sz, sum += r->sum;
        }

        void lazy() {
            if (!rev) return;
            if (l) l->rev = !l->rev;
            if (r) r->rev = !r->rev;
            swap(l, r);
            rev = false;
        }
    };

    vector<node> nodes;
    node *root;

    splay_tree(const vector<int>& a) {
        int n = a.size();
        nodes.reserve(n + 2);

        nodes.emplace_back(0);
        node *x = root = &nodes[0];
        for (int i = 0; i < n; ++i) {
            nodes.emplace_back(a[i]);
            x->r = &nodes.back();
            x->r->p = x;
            x = x->r;
        }
        nodes.emplace_back(0);
        x->r = &nodes.back();
        x->r->p = x;
        x = x->r;

        while (x) { x->update(); x = x->p; }
    }

    void rotate(node *x) {
        node *px = x->p; px->lazy(); x->lazy();
        node *y;
        if (x == px->l) { px->l = y = x->r; x->r = px; }
        else            { px->r = y = x->l; x->l = px; }
        x->p = px->p; px->p = x;
        if (y) y->p = px;
        if (x->p) (px == x->p->l ? x->p->l : x->p->r) = x;
        else root = x;
        px->update(); x->update();
    }

    void splay(node *x) {
        x->lazy();
        while (x->p) {
            node *px = x->p;
            node *gx = px->p;
            if (gx) rotate((x == px->l) == (px == gx->l)? px : x);
            rotate(x);
        }
    }

    // 0-index; root's left child will have size i.
    void get_by_index(int i) {
        node *x = root; x->lazy();
        while (true) {
            while (x->l && i < x->l->sz) { x = x->l; x->lazy(); }
            if (x->l) i -= x->l->sz;
            if (!i) break;
            i--;
            x = x->r; x->lazy();
        }
        splay(x);
    }

    node *get_interval(int i, int j) { // 1-index
        get_by_index(i -1);
        node *x = root;
        root = x->r;
        root->p = 0;
        get_by_index(j - i +1);
        x->r = root;
        root->p = x;
        root = x;
        return root->r->l;
    }

    void reverse(int i, int j) {
        if (i >= j) return;
        node *x = get_interval(i, j);
        x->rev = !x->rev;
    }

    ll sum(int i, int j) {
        if (i > j) return 0;
        return get_interval(i, j)->sum;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    splay_tree st(a);

    while (q--) {
        int op, l, r; cin >> op >> l >> r; // 0-index [l, r)
        if (op == 0) st.reverse(l+1, r);
        else cout << st.sum(l+1, r) << '\n';
    }

    return 0;
}
