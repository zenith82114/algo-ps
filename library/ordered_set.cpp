#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct splay_tree {
    struct node {
        node *l, *r, *p;
        int sz, val, val_min, val_max;

        node(int v) : l(0), r(0), p(0), sz(1), val(v), val_min(v), val_max(v) {}

        void update() {
            sz = 1;
            val_min = val_max = val;
            if (l) {
                sz += l->sz;
                val_min = min(val_min, l->val_min);
                val_max = max(val_max, l->val_max);
            }
            if (r) {
                sz += r->sz;
                val_min = min(val_min, r->val_min);
                val_max = max(val_max, r->val_max);
            }
        }
    };

    vector<node> nodes;
    node *root;
    int infty;

    // a must be sorted and duplicate-free
    splay_tree(const vector<int>& a, int num_queries, int infty = 2e9)
        : infty(infty)
    {
        int n = a.size();
        nodes.reserve(n + num_queries + 2);    // prevent reallocation

        nodes.emplace_back(-infty);
        node *x = root = &nodes[0];
        for (int i = 0; i < n; ++i) {
            nodes.emplace_back(a[i]);
            x->r = &nodes.back();
            x->r->p = x;
            x = x->r;
        }
        nodes.emplace_back(+infty);
        x->r = &nodes.back();
        x->r->p = x;
        x = x->r;

        while (x) { x->update(); x = x->p; }
    }

    void rotate(node *x) {
        node *px = x->p;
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
        while (x->p) {
            node *px = x->p;
            node *gx = px->p;
            if (gx) rotate((x == px->l) == (px == gx->l)? px : x);
            rotate(x);
        }
    }

    // 0-index; root's left child will have size i.
    void get_by_index(int i) {
        node *x = root;
        while (true) {
            while (x->l && i < x->l->sz) x = x->l;
            if (x->l) i -= x->l->sz;
            if (!i) break;
            i--;
            x = x->r;
        }
        splay(x);
    }

    node *lower_bound(int v) {
        node *x = root;
        while (v != x->val) {
            if (x->l && v <= x->l->val_max) x = x->l;
            else if (x->r && v > x->val) x = x->r;
            else break;
        }
        splay(x);
        return x;
    }

    void insert(int v) {
        node *x = lower_bound(v);
        if (v == x->val) return;

        int k = x->l->sz;
        root = x->l;
        root->p = 0;
        get_by_index(k-1);
        assert(!root->r);

        assert(nodes.size() < nodes.capacity());
        nodes.emplace_back(v);
        node *y = &nodes.back();
        y->p = root; root->r = y;
        root->p = x; x->l = root;
        root = x;

        y->update();
        root->l->update();
        root->update();
    }

    void erase(int v) {
        node *x = lower_bound(v);
        if (v != x->val) return;

        node *L = x->l, *R = x->r;
        int k = L->sz;
        root = L;
        root->p = 0;
        get_by_index(k-1);
        assert(!root->r);
        root->r = R; R->p = root;
        root->update();
        x->l = x->r = 0;
    }

    int get_kth(int k) { // 1-index
        if (k > root->sz - 2) return -1;
        get_by_index(k);
        return root->val;
    }

    int count_le(int v) {
        node *x = lower_bound(v);
        return x->l->sz - 1 + (x->val == v);
    }

    int max_le(int v) {
        node *x = lower_bound(v);
        if (x->val == v) return v;
        return x->l->val_max > -infty ? x->l->val_max : -1;
    }

    int min_ge(int v) {
        node *x = lower_bound(v);
        return x->val < +infty ? x->val : -1;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    splay_tree st(a, q);

    while (q--) {
        int op, x; cin >> op >> x;
        if (op == 0) st.insert(x); else
        if (op == 1) st.erase(x); else
        if (op == 2) cout << st.get_kth(x) << '\n'; else
        if (op == 3) cout << st.count_le(x) << '\n'; else
        if (op == 4) cout << st.max_le(x) << '\n'; else
        if (op == 5) cout << st.min_ge(x) << '\n';
    }

    return 0;
}
