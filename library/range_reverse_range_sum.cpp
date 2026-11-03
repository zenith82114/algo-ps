#include<bits/stdc++.h>
#include"library/splay_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct node : splay_node_base<node> {
    int val;
    ll sum;
    bool rev;

    node(int v = 0) : val(v), sum(v), rev(false) {}

    void update() {
        splay_node_base::update();
        sum = val;
        if (l) sum += l->sum;
        if (r) sum += r->sum;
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
    vector<node> nodes;

    splay_tree(const vector<int>& a) {
        int n = a.size();
        nodes.reserve(n);
        init(n, [&](int i) { return &nodes.emplace_back(a[i]); });
    }

    void reverse(int l, int r) {
        apply(l, r, [](node *x) { x->rev = !x->rev; });
        node *x = range(l, r);
        if (x) x->rev = !x->rev;
    }

    ll get_sum(int l, int r) {
        node *x = range(l, r);
        return x ? x->sum : 0;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    splay_tree st(a);

    while (q--) {
        int op, l, r; cin >> op >> l >> r;
        if (op == 0) st.reverse(l, r);
        else cout << st.get_sum(l, r) << '\n';
    }

    return 0;
}
