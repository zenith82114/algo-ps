// Adapted from AtCoder Library
#pragma once
#include<algorithm>
#include<cassert>
#include<functional>
#include<optional>
#include<type_traits>
#include<vector>

// `(S, op)` is a monoid, and `e()` returns the identity for `op`.
template <class S, auto op, auto e>
struct segment_tree {
    static_assert(std::is_convertible_v<decltype(op), std::function<S(S, S)>>);
    static_assert(std::is_convertible_v<decltype(e), std::function<S()>>);

    int n, N;
    std::vector<S> d;

    void update(int i) { d[i] = op(d[2*i], d[2*i + 1]); }

    segment_tree() : segment_tree(0) {}
    explicit segment_tree(int n) : segment_tree(std::vector<S>(n, e())) {}
    explicit segment_tree(const std::vector<S>& v) : n(v.size()) {
        N = 1; while (N < n) N *= 2;
        d.assign(2*N, e());
        std::copy(v.begin(), v.end(), d.begin() + N);
        for (int i = N-1; i >= 1; --i) update(i);
    }

    void set(int i, S x) {
        d[i += N] = x;
        for (i >>= 1; i > 0; i >>= 1) update(i);
    }

    S get(int i) const { return d[i + N]; }

    // Returns `op(a[l .. r-1])`; `e()` if `l == r`.
    S prod(int l, int r) const {
        assert(l <= r);
        S sl = e(), sr = e();
        for (l += N, r += N; l < r; l >>= 1, r >>= 1) {
            if (l&1) sl = op(sl, d[l++]);
            if (r&1) sr = op(d[--r], sr);
        }
        return op(sl, sr);
    }

    S all_prod() const { return d[1]; }

    // Returns an index `r` that satisfies both of the following:
    // - `r = l` or `f(op(a[l] .. a[r-1])) = true`
    // - `r = n` or `f(op(a[l] .. a[r])) = false`
    //
    // If `f` is monotone, this is the maximum `r` that satisfies `f(op(a[l] .. a[r-1])) = true`.
    //
    // Takes O(log n) time rather than O(log^2 n).
    // Requires `f(e()) = true` and that `f` have no side effect.
    template <class F>
    int max_right(int l, F f) const {
        assert(0 <= l && l <= n);
        assert(f(e()));
        if (l == n) return n;

        // Invariant: acc = op(a[l] .. a[start(i)-1]), f(acc) = true
        S acc = e();
        int i = l + N;

        while (true) {
            while (i % 2 == 0) i /= 2;
            S nxt = op(acc, d[i]);
            if (!f(nxt)) break;
            acc = nxt;
            ++i;
            if ((i & -i) == i) return n;
        }
        while (i < N) {
            i = 2*i;
            S nxt = op(acc, d[i]);
            if (f(nxt)) {
                acc = nxt;
                ++i;
            }
        }
        return i - N;
    }

    // Returns an index `l` that satisfies both of the following:
    // - `l = r` or `f(op(a[l] .. a[r-1])) = true`
    // - `l = 0` or `f(op(a[l-1] .. a[r-1])) = false`
    //
    // If `f` is monotone, this is the minimum `l` that satisfies `f(op(a[l] .. a[r-1])) = true`.
    //
    // Takes O(log n) time rather than O(log^2 n).
    // Requires `f(e()) = true` and that `f` have no side effect.
    template <class F>
    int min_left(int r, F f) const {
        assert(0 <= r && r <= n);
        assert(f(e()));
        if (r == 0) return 0;

        // Invariant: acc = op(a[end(i)+1] .. a[r-1]), f(acc) = true
        S acc = e();
        int i = r + N;

        while (true) {
            --i;
            while (i > 1 && i % 2 == 1) i /= 2;
            S nxt = op(d[i], acc);
            if (!f(nxt)) break;
            acc = nxt;
            if ((i & -i) == i) return 0;
        }
        while (i < N) {
            i = 2*i + 1;
            S nxt = op(d[i], acc);
            if (f(nxt)) {
                acc = nxt;
                --i;
            }
        }
        return i + 1 - N;
    }
};

// Makes a semigroup `(S, op)` into a monoid by adding an identity element `nullopt`.
// Useful when `op` has no natural identity.
template <class S, auto op>
struct adjoin_identity {
    using T = std::optional<S>;
    static T op_(T a, T b) {
        if (!a) return b;
        if (!b) return a;
        return op(*a, *b);
    }
    static T e_() { return std::nullopt; }
};

// `(S, op)` is a semigroup; elements are stored as `std::optional<S>`, with `nullopt` as the identity.
template <class S, auto op>
using semigroup_segment_tree =
    segment_tree<std::optional<S>, adjoin_identity<S, op>::op_, adjoin_identity<S, op>::e_>;

// `F` is a set of maps `f : S -> S`.
// `Map(f, x)` returns `f(x)`.
// `F` is closed under `Compose` and contains the identity map `Id`.
// `Compose(f, g)` returns `f ∘ g`, i.e. `g` is applied first.
template <class S, class F, auto Map, auto Compose, auto Id>
struct dual_segment_tree {
    static_assert(std::is_convertible_v<decltype(Map), std::function<S(F, S)>>);
    static_assert(std::is_convertible_v<decltype(Compose), std::function<F(F, F)>>);
    static_assert(std::is_convertible_v<decltype(Id), std::function<F()>>);

    int N, lgN;
    std::vector<S> d;
    std::vector<F> lz;

    void apply_internal(int i, F f) {
        if (i < N) lz[i] = Compose(f, lz[i]);
        else d[i - N] = Map(f, d[i - N]);
    }

    void push(int i) {
        apply_internal(2*i, lz[i]);
        apply_internal(2*i + 1, lz[i]);
        lz[i] = Id();
    }

    dual_segment_tree() : dual_segment_tree(std::vector<S>()) {}
    explicit dual_segment_tree(int n, S x) : dual_segment_tree(std::vector<S>(n, x)) {}
    explicit dual_segment_tree(const std::vector<S>& v) {
        int n = v.size();
        N = 1; lgN = 0; while (N < n) N *= 2, ++lgN;
        d.assign(N, S());
        std::copy(v.begin(), v.end(), d.begin());
        lz.assign(N, Id());
    }

    void set(int i, S x) {
        i += N;
        for (int k = lgN; k > 0; --k) push(i >> k);
        d[i - N] = x;
    }

    S get(int i) {
        i += N;
        for (int k = lgN; k > 0; --k) push(i >> k);
        return d[i - N];
    }

    void apply(int i, F f) {
        i += N;
        for (int k = lgN; k > 0; --k) push(i >> k);
        d[i - N] = Map(f, d[i - N]);
    }

    // Performs `a[i] <- f(a[i])` for all `l <= i < r`.
    // `l >= r` is a no-op.
    void apply(int l, int r, F f) {
        if (l >= r) return;

        l += N; r += N;
        for (int k = lgN; k > 0; --k) {
            if ((l >> k << k) != l) push(l >> k);
            if ((r >> k << k) != r) push((r-1) >> k);
        }
        for (; l < r; l >>= 1, r >>= 1) {
            if (l&1) apply_internal(l++, f);
            if (r&1) apply_internal(--r, f);
        }
    }
};

// `(S, op)` is a monoid, and `e()` returns the identity for `op`.
// `F` is a set of maps `f : S -> S` that satisfies `f(op(x, y)) = op(f(x), f(y))`.
// `Map(f, x)` returns `f(x)`.
// `F` is closed under `Compose` and contains the identity map `Id`.
// `Compose(f, g)` returns `f ∘ g`, i.e. `g` is applied first.
template <class S, auto op, auto e, class F, auto Map, auto Compose, auto Id>
struct lazy_segment_tree {
    static_assert(std::is_convertible_v<decltype(op), std::function<S(S, S)>>);
    static_assert(std::is_convertible_v<decltype(e), std::function<S()>>);
    static_assert(std::is_convertible_v<decltype(Map), std::function<S(F, S)>>);
    static_assert(std::is_convertible_v<decltype(Compose), std::function<F(F, F)>>);
    static_assert(std::is_convertible_v<decltype(Id), std::function<F()>>);

    int N, lgN;
    std::vector<S> d;
    std::vector<F> lz;

    void update(int i) { d[i] = op(d[2*i], d[2*i + 1]); }

    void apply_internal(int i, F f) {
        d[i] = Map(f, d[i]);
        if (i < N) lz[i] = Compose(f, lz[i]);
    }

    void push(int i) {
        apply_internal(2*i, lz[i]);
        apply_internal(2*i + 1, lz[i]);
        lz[i] = Id();
    }

    lazy_segment_tree() : lazy_segment_tree(0) {}
    explicit lazy_segment_tree(int n) : lazy_segment_tree(std::vector<S>(n, e())) {}
    explicit lazy_segment_tree(const std::vector<S>& v) {
        int n = v.size();
        N = 1; lgN = 0; while (N < n) N *= 2, ++lgN;
        d.assign(2*N, e());
        std::copy(v.begin(), v.end(), d.begin() + N);
        for (int i = N-1; i >= 1; --i) update(i);
        lz.assign(N, Id());
    }

    void set(int i, S x) {
        i += N;
        for (int k = lgN; k > 0; --k) push(i >> k);
        d[i] = x;
        for (int k = 1; k <= lgN; ++k) update(i >> k);
    }

    S get(int i) {
        i += N;
        for (int k = lgN; k > 0; --k) push(i >> k);
        return d[i];
    }

    // Returns `op(a[l .. r-1])`; `e()` if `l == r`.
    S prod(int l, int r) {
        assert(l <= r);
        if (l == r) return e();

        l += N; r += N;
        for (int k = lgN; k > 0; --k) {
            if ((l >> k << k) != l) push(l >> k);
            if ((r >> k << k) != r) push((r-1) >> k);
        }

        S sl = e(), sr = e();
        for (; l < r; l >>= 1, r >>= 1) {
            if (l&1) sl = op(sl, d[l++]);
            if (r&1) sr = op(d[--r], sr);
        }

        return op(sl, sr);
    }

    S all_prod() const { return d[1]; }

    void apply(int i, F f) {
        i += N;
        for (int k = lgN; k > 0; --k) push(i >> k);
        d[i] = Map(f, d[i]);
        for (int k = 1; k <= lgN; ++k) update(i >> k);
    }

    // Performs `a[i] <- f(a[i])` for all `l <= i < r`.
    // `l >= r` is a no-op.
    void apply(int l, int r, F f) {
        if (l >= r) return;

        l += N; r += N;
        for (int k = lgN; k > 0; --k) {
            if ((l >> k << k) != l) push(l >> k);
            if ((r >> k << k) != r) push((r-1) >> k);
        }
        {
            int l2 = l, r2 = r;
            for (; l < r; l >>= 1, r >>= 1) {
                if (l&1) apply_internal(l++, f);
                if (r&1) apply_internal(--r, f);
            }
            l = l2; r = r2;
        }
        for (int k = 1; k <= lgN; ++k) {
            if ((l >> k << k) != l) update(l >> k);
            if ((r >> k << k) != r) update((r-1) >> k);
        }
    }
};

// Extends `Map` to `std::optional<S>` so that every map fixes `nullopt`.
template <class S, class F, auto Map>
struct lift_map {
    using T = std::optional<S>;
    static T map_(F f, T x) { return x ? T(Map(f, *x)) : x; }
};

// `(S, op)` is a semigroup; elements are stored as `std::optional<S>`, with `nullopt` as the identity.
// `F`, `Map`, `Compose` and `Id` are as in `lazy_segment_tree`, with `Map` acting on `S`.
template <class S, auto op, class F, auto Map, auto Compose, auto Id>
using semigroup_lazy_segment_tree =
    lazy_segment_tree<std::optional<S>, adjoin_identity<S, op>::op_, adjoin_identity<S, op>::e_,
                      F, lift_map<S, F, Map>::map_, Compose, Id>;
