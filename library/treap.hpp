#pragma once
#include<random>
#include<utility>

// CRTP base: derive as `struct node : treap_node_base<node> { ... };`
// A derived node may hide `update()` to maintain extra fields; it must call `treap_node_base::update()`.
// In particular, `update()` can maintain parent pointers since it is called on every node after its children change.
// A derived node may hide `push()` to propagate lazy tags to its children.
// A node's own aggregates must already reflect its pending tag.
template<class Node>
struct treap_node_base {
    inline static std::default_random_engine rng;

    Node *l = nullptr, *r = nullptr;
    unsigned prio = rng();
    int sz = 1;

    void update() {
        sz = 1;
        if (l) sz += l->sz;
        if (r) sz += r->sz;
    }

    void push() {}
};

// Nodes are owned by the caller; `treap_base` only links them.
template<class Node>
struct treap_base {
    // Builds a treap over nodes make(s), ..., make(e-1) in O(e-s).
    template<class F>
    static Node* build(int s, int e, F&& make) {
        if (s >= e) return nullptr;
        int m = (s + e)/2;
        Node *t = make(m);
        t->l = build(s, m, make);
        t->r = build(m+1, e, make);
        heapify(t);
        t->update();
        return t;
    }

    // Splits `t` into `u` and `v` so that `u` gets the first `n` nodes in `t`.
    static void split(Node *t, Node *&u, Node *&v, int n) {
        if (!t) { u = v = nullptr; return; }
        t->push();
        int k = t->l ? t->l->sz : 0;
        if (n <= k) split(t->l, u, t->l, n),     v = t;
        else        split(t->r, t->r, v, n-k-1), u = t;
        t->update();
    }

    static void merge(Node *&t, Node *u, Node *v) {
        if (!u || !v) { t = u ? u : v; return; }
        if (u->prio > v->prio) u->push(), merge(u->r, u->r, v), t = u;
        else                   v->push(), merge(v->l, u, v->l), t = v;
        t->update();
    }

private:
    static void heapify(Node *t) {
        Node *mx = t;
        if (t->l && t->l->prio > mx->prio) mx = t->l;
        if (t->r && t->r->prio > mx->prio) mx = t->r;
        if (mx != t) {
            std::swap(t->prio, mx->prio);
            heapify(mx);
        }
    }
};
