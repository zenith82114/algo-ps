/*
 * 신촌지역 대학생 프로그래밍 대회 동아리 연합 여름 대회 (SUAPC 2020) Div. 1
 * L. 카드 셔플
 * BOJ 19589
 *
 * treap
 * Date: 2026.11.25
 */

#include<bits/stdc++.h>
#include"library/treap.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct node : treap_node_base<node> { int val; };

struct treap : treap_base<node> {
    int n;
    vector<node> nodes;
    node *root;

    node* build(int n) {
        return treap_base::build(1, n+1, [&](int i) {
            nodes[i-1].val = i;
            return &nodes[i-1];
        });
    }

    treap(int n) : n(n), nodes(n), root(build(n)) {}

    void shift_left(int l, int r) {
        if (l == 0) return;
        node *u, *v;
        split(root, root, v, r);
        split(root, u, root, l);
        merge(root, root, u);
        merge(root, root, v);
    }

    void shift_right(int l, int r) {
        if (r == n) return;
        node *u, *v;
        split(root, root, v, r);
        split(root, u, root, l);
        merge(root, v, root);
        merge(root, u, root);
    }

    void riffle(int l, int r) {
        node *u, *v;
        split(root, root, v, r);
        split(root, u, root, l);

        int d = r - l;
        vector<int> rbuf; rbuf.reserve(d);
        read_recurse(root, rbuf);

        vector<int> wbuf; wbuf.reserve(d);
        for (int i = 0, j = (d+1)/2; j < d; ++i, ++j) {
            wbuf.push_back(rbuf[i]);
            wbuf.push_back(rbuf[j]);
        }
        if (d&1) wbuf.push_back(rbuf[d/2]);
        auto iter = wbuf.begin();
        write_recurse(root, iter);

        merge(root, u, root);
        merge(root, root, v);
    }

    void read_recurse(node *t, vector<int>& buf) {
        if (!t) return;
        read_recurse(t->l, buf);
        buf.push_back(t->val);
        read_recurse(t->r, buf);
    }

    void write_recurse(node *t, vector<int>::iterator& iter) {
        if (!t) return;
        write_recurse(t->l, iter);
        t->val = *(iter++);
        write_recurse(t->r, iter);
    }

    void print_recurse(node *t) {
        if (!t) return;
        print_recurse(t->l);
        cout << t->val << ' ';
        print_recurse(t->r);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    treap T(n);
    while (q--) {
        int op, l, r; cin >> op >> l >> r;
        --l;
        if (op == 1) T.shift_left(l, r); else
        if (op == 2) T.shift_right(l, r); else
        T.riffle(l, r);
    }
    T.print_recurse(T.root);
    return 0;
}
