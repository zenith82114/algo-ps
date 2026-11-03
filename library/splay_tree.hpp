#pragma once

// CRTP base: derive as `struct node : splay_node_base<node> { ... };`
// A derived node may hide `update()` to maintain extra fields; it must call `splay_node_base::update()`.
// A derived node may hide `push()` to propagate lazy tags to its children.
// A node's own aggregates must already reflect its pending tag.
// `node` must be default-constructible even if the dummies will be given.
template<class Node>
struct splay_node_base {
    Node *l = nullptr, *r = nullptr, *p = nullptr;
    int sz = 1;

    void update() {
        sz = 1;
        if (l) sz += l->sz;
        if (r) sz += r->sz;
    }

    void push() {}
};

// Nodes are owned by the caller; `splay_tree_base` only links them.
// All indices are 0-based and exclude the dummies.
// `init()` must be called before any other operation.
template<class Node>
struct splay_tree_base {
    Node *root = nullptr;

    splay_tree_base() = default;
    splay_tree_base(const splay_tree_base&) = delete;
    splay_tree_base& operator=(const splay_tree_base&) = delete;

    // Builds a tree over nodes `make(0), ..., make(n-1)` in O(n),
    // with copies of `lo` and `hi` as the dummies at both ends.
    template<class F>
    void init(int n, F&& make, Node lo = Node(), Node hi = Node()) {
        this->lo = lo; this->hi = hi;
        root = build(-1, n+1, [&](int i) {
            return i == -1 ? &this->lo : i == n ? &this->hi : make(i);
        });
    }

    int size() const { return root->sz - 2; }

    // Rotates `x` up until its parent is `g`.
    // Every node on the path from `g` (exclusive) down to `x` must already be pushed.
    void splay(Node *x, Node *g = nullptr) {
        while (x->p != g) {
            Node *px = x->p, *gx = px->p;
            if (gx != g) rotate((x == px->l) == (px == gx->l) ? px : x);
            rotate(x);
        }
        if (!g) root = x;
    }

    // Returns the subtree holding [l, r), or nullptr if empty.
    // Ancestors of the subtree are root->r and root.
    Node* range(int l, int r) {
        splay_at(l, nullptr);
        splay_at(r+1, root);
        return root->r->l;
    }

    // Calls `f` on the subtree holding [l, r) if nonempty, then updates its ancestors.
    // `f` should tag the subtree's root and bring that root's aggregates up to date.
    template<class F>
    void apply(int l, int r, F&& f) {
        Node *t = range(l, r);
        if (t) f(t);
        root->r->update();
        root->update();
    }

    // Inserts a detached tree `t` so that its first node gets index i.
    void insert(int i, Node *t) {
        range(i, i);
        root->r->l = t; t->p = root->r;
        root->r->update();
        root->update();
    }

    // Detaches and returns the subtree holding [l, r), or nullptr if empty.
    Node* erase(int l, int r) {
        Node *t = range(l, r);
        root->r->l = nullptr;
        if (t) t->p = nullptr;
        root->r->update();
        root->update();
        return t;
    }

private:
    Node lo, hi;

    template<class F>
    static Node* build(int s, int e, F&& make) {
        if (s >= e) return nullptr;
        int m = (s + e)>>1;
        Node *t = make(m);
        if ((t->l = build(s,   m, make))) t->l->p = t;
        if ((t->r = build(m+1, e, make))) t->r->p = t;
        t->update();
        return t;
    }

    // Splays the node index i, counting the left dummy as 0, up to below `g`.
    void splay_at(int i, Node *g) {
        Node *x = root;
        while (true) {
            x->push();
            int k = x->l ? x->l->sz : 0;
            if (i < k) x = x->l;
            else if (i == k) break;
            else i -= k+1, x = x->r;
        }
        splay(x, g);
    }

    static void rotate(Node *x) {
        Node *px = x->p, *y;
        if (x == px->l) { px->l = y = x->r; x->r = px; }
        else            { px->r = y = x->l; x->l = px; }
        x->p = px->p; px->p = x;
        if (y) y->p = px;
        if (x->p) (px == x->p->l ? x->p->l : x->p->r) = x;
        px->update(); x->update();
    }
};
