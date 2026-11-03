#include<bits/stdc++.h>
#include"library/splay_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct node : splay_node_base<node> {
    int val, val_min, val_max;

    node(int v = 0) : val(v), val_min(v), val_max(v) {}

    void update() {
        splay_node_base::update();
        val_min = val_max = val;
        if (l) {
            val_min = min(val_min, l->val_min);
            val_max = max(val_max, l->val_max);
        }
        if (r) {
            val_min = min(val_min, r->val_min);
            val_max = max(val_max, r->val_max);
        }
    }
};

struct ordered_set : splay_tree_base<node> {
    deque<node> pool;   // deques never invalidate pointers/refs to elements upon insertion/deletion
    int inf;

    // a must be sorted and duplicate-free.
    ordered_set(const vector<int>& a, int inf) : inf(inf) {
        init(a.size(), [&](int i) { return &pool.emplace_back(a[i]); }, node(-inf), node(inf));
    }

    // Splays the node holding the smallest value >= v (possibly the right dummy) to root.
    node* lower_bound(int v) {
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
        splay_tree_base::insert(x->l->sz - 1, &pool.emplace_back(v));
    }

    void erase(int v) {
        node *x = lower_bound(v);
        if (v != x->val) return;
        splay_tree_base::erase(x->l->sz - 1, x->l->sz);
    }

    int get_kth(int k) { // 1-based
        assert(k > 0);
        if (k > size()) return inf;
        return range(k-1, k)->val;
    }

    int count_le(int v) {
        node *x = lower_bound(v);
        return x->l->sz - 1 + (x->val == v);
    }

    int max_le(int v) {
        node *x = lower_bound(v);
        return x->val == v ? v : x->l->val_max;
    }

    int min_ge(int v) {
        return lower_bound(v)->val;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    const int inf = 2e9;
    ordered_set st(a, inf);

    while (q--) {
        int op, x; cin >> op >> x;
        if (op == 0) st.insert(x); else
        if (op == 1) st.erase(x); else
        if (op == 2) cout << (st.size() < x ? -1 : st.get_kth(x)) << '\n'; else
        if (op == 3) cout << st.count_le(x) << '\n'; else
        if (op == 4) {
            int y = st.max_le(x);
            cout << (y == -inf ? -1 : y) << '\n';
        } else
        if (op == 5) {
            int y = st.min_ge(x);
            cout << (y == inf ? -1 : y) << '\n';
        }
    }

    return 0;
}
