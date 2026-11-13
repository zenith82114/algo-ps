#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/splay_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<998244353>;

struct node : splay_node_base<node> {
    mint val = 0, sum = 0, a = 1, b = 0;
    bool rev = false;

    node(int v = 0) : val(v), sum(v) {};

    void update() {
        splay_node_base::update();
        sum = val;
        if (l) sum += l->sum;
        if (r) sum += r->sum;
    }

    void apply(mint a, mint b) {
        val = a*val + b;
        sum = a*sum + b*sz;
        this->a *= a;
        this->b = a*this->b + b;
    }

    void push() {
        if (a != 1 || b != 0) {
            if (l) l->apply(a, b);
            if (r) r->apply(a, b);
            a = 1; b = 0;
        }
        if (rev) {
            swap(l, r);
            if (l) l->rev = !l->rev;
            if (r) r->rev = !r->rev;
            rev = false;
        }
    }
};

struct splay_tree : splay_tree_base<node> {
    deque<node> nd;

    splay_tree(const vector<int>& a) {
        init(a.size(), [&](int i) { return &nd.emplace_back(a[i]); });
    }
    void insert(int i, int v) {
        splay_tree_base::insert(i, &nd.emplace_back(v));
    }
    void erase(int i) {
        splay_tree_base::erase(i, i+1);
    }
    void reverse(int l, int r) {
        splay_tree_base::apply(l, r, [](node *x) { x->rev = !x->rev; });
    }
    void apply(int l, int r, int a, int b) {
        splay_tree_base::apply(l, r, [&](node *x) { x->apply(a, b); });
    }
    mint get_sum(int l, int r) {
        return splay_tree_base::range(l, r)->sum;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    splay_tree T(a);
    while (q--) {
        int t; cin >> t;
        switch (t) {
            case 0: {
                int i, x; cin >> i >> x;
                T.insert(i, x);
                break;
            }
            case 1: {
                int i; cin >> i;
                T.erase(i);
                break;
            }
            case 2: {
                int l, r; cin >> l >> r;
                T.reverse(l, r);
                break;
            }
            case 3: {
                int l, r, b, c; cin >> l >> r >> b >> c;
                T.apply(l, r, b, c);
                break;
            }
            case 4: {
                int l, r; cin >> l >> r;
                cout << T.get_sum(l, r) << '\n';
                break;
            }
            default: break;
        }
    }
    return 0;
}
