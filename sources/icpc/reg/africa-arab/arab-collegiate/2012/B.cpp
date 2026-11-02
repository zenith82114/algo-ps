/*
 * ICPC, Regionals, Africa and Arab, 2012 Arab Collegiate Programming Contest
 * B. No Name
 * QOJ 12967
 *
 * treap
 * Date: 2026.11.2
 */

#include<bits/stdc++.h>
#include"library/treap.hpp"
using namespace std;

struct node : treap_node_base<node> {
    char chr;
    node(char c) : chr(c) {}
};

struct treap : treap_base<node> {
    deque<node> pool;   // deques never invalidate pointers/refs to elements upon insertion/deletion
    node *root;

    treap(const string& s) : root(build(s)) {}

    node* build(const string& s) {
        return treap_base::build(0, s.size(), [&](int i) {
            return &pool.emplace_back(s[i]);
        });
    }

    void insert(const string& s, int i) {
        node *u;
        split(root, u, root, i);
        node *v = build(s);
        merge(u, u, v);
        merge(root, u, root);
    }

    void print(int i, int j) {
        node *u, *v;
        split(root, root, v, j + 1);
        split(root, u, root, i);
        print_recurse(root);
        cout << '\n';
        merge(root, root, v);
        merge(root, u, root);
    }

    void print_recurse(node *t) {
        if (!t) return;
        print_recurse(t->l);
        cout << t->chr;
        print_recurse(t->r);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        string s; cin >> s;
        treap tr(s);

        bool go = true;
        while (go) {
            char op; cin >> op;
            if (op == 'I') {
                int i; cin >> s >> i;
                tr.insert(s, i);
            }
            else if (op == 'P') {
                int i, j; cin >> i >> j;
                tr.print(i, j);
            }
            else { // 'E'
                cin >> s; // "ND"
                go = false;
            }
        }
    }

    return 0;
}
