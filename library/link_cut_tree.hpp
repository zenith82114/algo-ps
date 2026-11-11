#pragma once
#include<utility>

// CRTP base: derive as `struct node : link_cut_node_base<node> { ... };`
// A derived node may hide `update()` to maintain extra fields; it must call `link_cut_node_base::update()`.
// A derived node may hide `push()` to push extra lazy tags to its children; it must call `link_cut_node_base::push()`.
// A node's own aggregates must already reflect its pending tag.
template<class Node>
struct link_cut_node_base {
    // p is an auxiliary tree (splay tree) edge if pointed back, or a path-parent pointer otherwise.
    Node *l = nullptr, *r = nullptr, *p = nullptr;
    bool rev = false;

    void update() {}

    void push() {
        if (!rev) return;
        if (l) l->rev = !l->rev;
        if (r) r->rev = !r->rev;
        std::swap(l, r);
        rev = false;
    }

    void set_r(Node *c) { r = c; }
};

// Nodes are owned by the caller; `link_cut_tree_base` only links them.
template<class Node>
struct link_cut_tree_base {
    // Leaves x pushed; ancestors above the grandparent may still hold tags.
    static void splay(Node *x) {
        while (!is_root(x)) {
            Node *px = x->p;
            if (!is_root(px)) px->p->push();
            px->push(); x->push();
            if (!is_root(px)) rotate((x == px->l) == (px == px->p->l) ? px : x);
            rotate(x);
        }
        x->push();
    }

    // Establishes the preferred path from root to x,
    // then returns the node that was in the old preferred path and closest to x.
    // x becomes the root of its auxiliary tree with `x->r` empty.
    static Node* access(Node *x) {
        splay(x);
        x->set_r(nullptr);
        x->update();
        Node *y = x;
        while (x->p) {
            Node *px = x->p;
            y = px;
            splay(px);
            px->set_r(x);
            px->update();
            splay(x);
        }
        return y;
    }

    static Node* get_parent(Node *x) {
        access(x);
        x = x->l;
        if (!x) return nullptr;
        x->push();
        while (x->r) { x = x->r; x->push(); }
        splay(x);
        return x;
    }

    // Returns the root of the tree containing x.
    static Node* get_root(Node *x) {
        access(x);
        while (true) {
            x->push();
            if (!x->l) break;
            x = x->l;
        }
        splay(x);
        return x;
    }

    // Makes x the root of its tree.
    static void make_root(Node *x) {
        access(x);
        x->rev = !x->rev;
    }

    static bool same_tree(Node *x, Node *y) {
        return get_root(x) == get_root(y);
    }

    // Attaches x as a child of y. x must be a root.
    // x and y must not be in the same tree.
    static void link(Node *x, Node *y) {
        access(x);
        access(y);
        x->l = y;
        y->p = x;
        x->update();
    }

    // Detaches x from its parent.
    static void cut(Node *x) {
        access(x);
        if (x->l) x->l->p = nullptr;
        x->l = nullptr;
        x->update();
    }

    // x and y must be in the same tree.
    static Node* lca(Node *x, Node *y) {
        access(x);
        return access(y);
    }

private:
    // Whether x is the root of an auxiliary tree.
    static bool is_root(Node *x) {
        return !x->p || (x->p->l != x && x->p->r != x);
    }

    static void rotate(Node *x) {
        Node *px = x->p, *y;
        if (x == px->l) { px->l = y = x->r; x->r = px; }
        else            { px->r = y = x->l; x->l = px; }
        x->p = px->p; px->p = x;
        if (y) y->p = px;
        if (x->p) {
            if      (px == x->p->l) x->p->l = x;
            else if (px == x->p->r) x->p->r = x;
        }
        px->update(); x->update();
    }
};
