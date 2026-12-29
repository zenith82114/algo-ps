#pragma once
#include<algorithm>
#include<cassert>
#include<chrono>
#include<limits>
#include<random>
#include<utility>
#include<vector>
#include"convolution.hpp"

template <class T>
std::vector<T> poly_add(const std::vector<T>& f, const std::vector<T>& g) {
    size_t df = f.size(), dg = g.size();
    std::vector<T> h(f);

    for (size_t i = 0; i < std::min(df, dg); ++i) h[i] += g[i];
    for (size_t i = df; i < dg; ++i) h.push_back(g[i]);
    return h;
}

// Returns g such that f(x)g(x) = 1 (mod x^m), at most up to x^(m-1) term.
// Newton's method O(m log m).
template <class T>
std::vector<T> formal_power_series_inv(const std::vector<T>& f, size_t m) {
    assert(!f.empty() && f[0] != 0);

    size_t n = f.size();
    std::vector<T> g { f[0].inv() };

    for (size_t k = 1; k < m; k <<= 1) {
        // Invariant: f(x)g(x) = 1 (mod x^k)
        std::vector<T> h(f.begin(), f.begin() + std::min(n, 2*k));
        h = convolve(h, g);
        for (T& x : h) x = -x;
        h[0] += 2;
        g = convolve(g, h);
        if (g.size() > 2*k) g.resize(2*k);
    }
    if (g.size() > m) g.resize(m);
    return g;
}

namespace polynomial_detail {
template <class T>
void trim(std::vector<T>& f, size_t sz = std::numeric_limits<size_t>::max()) {
    if (f.size() > sz) f.resize(sz);
    while (!f.empty() && f.back() == 0) f.pop_back();
}
} // namespace polynomial_detail

// Returns q, r such that f(x) = g(x)q(x) + r(x) and deg(r) < deg(g).
// g must not be empty or contain trailing zeros.
// f may be empty but must not contain trailing zeros.
// Trailing zeros in q and r are removed (empty if constantly zero).
template <class T>
std::pair<std::vector<T>, std::vector<T>> poly_div(const std::vector<T>& f, const std::vector<T>& g) {
    using namespace polynomial_detail;
    assert(!g.empty() && g.back() != 0);
    assert(f.empty() || f.back() != 0);

    size_t n = f.size(), m = g.size();
    if (n < m) return {{}, f};

    std::vector<T> fR(f), gR(g);
    std::reverse(fR.begin(), fR.end()); trim(fR);
    std::reverse(gR.begin(), gR.end()); trim(gR);

    auto q = convolve(fR, formal_power_series_inv(gR, n - m + 1));
    q.resize(n - m + 1, 0);
    std::reverse(q.begin(), q.end()); trim(q);

    std::vector<T> r(m - 1);
    auto gq = convolve(g, q);
    for (size_t i = 0; i < m - 1; ++i) r[i] = f[i] - gq[i];
    trim(r);

    return {q, r};
}

template <class T>
std::vector<T> poly_pow_mod(std::vector<T> f, long long e, const std::vector<T>& g) {
    std::vector<T> h {1};
    for (; e > 0; e /= 2) {
        if (e & 1) h = poly_div(convolve(h, f), g).second;
        f = poly_div(convolve(f, f), g).second;
    }
    return h;
}

// Plain Euclidean method; quadratic worst-case bound.
template <class T>
std::vector<T> poly_gcd(std::vector<T> f, std::vector<T> g) {
    while (!g.empty()) {
        auto r = poly_div(f, g).second;
        f = g; g = r;
    }
    for (T& a : f) a /= f.back();
    return f;
}

namespace polynomial_detail {
template <class T>
void split(std::vector<T> g, std::vector<T>& roots) {
    size_t d = g.size();
    assert(d > 0);
    if (d == 1) return;
    if (d == 2) {
        roots.push_back(-g[0] / g[1]);
        return;
    }

    static std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    static long long p = T::mod();
    std::uniform_int_distribution<long long> dist(0, p-1);
    while (true) {
        std::vector<T> h(d-1);
        for (size_t i = 0; i < d-1; ++i) h[i] = dist(rng);
        trim(h);
        auto u = poly_pow_mod(h, (p-1)/2, g);
        if (u.empty()) u.emplace_back(0);
        u[0] -= 1; trim(u);
        auto g1 = poly_gcd(g, u);
        if (g1.size() == 1 || g1.size() == d) continue;
        auto g2 = poly_div(g, g1).first;
        polynomial_detail::split(g1, roots);
        polynomial_detail::split(g2, roots);
        return;
    }
}
} // namespace polynomial_detail

// Returns the distinct roots of `f`.
// `p` = `T::mod()` must be an odd prime.
// Cantor-Zassenhaus; expected `O(n^2 + n log^2 n log p)` due to naive poly-GCD.
template <class T>
std::vector<T> roots_mod_prime(std::vector<T> f) {
    if (f.size() == 1) return {};

    auto g = poly_pow_mod({0, 1}, T::mod(), f);
    if (g.size() < 2) g.resize(2);
    g[1] -= 1; polynomial_detail::trim(g);
    g = poly_gcd(f, g);

    std::vector<T> roots;
    polynomial_detail::split(g, roots);
    return roots;
}

// Evaluates `f(w^0) .. f(w^(m-1))`.
template <class T>
std::vector<T> chirp_z_transform(const std::vector<T>& f, T w, int m) {
    const int n = f.size();
    std::vector<T> wpow(n), a(n), b(n + m);

    T wp(1);
    b[0] = 1;
    for (int i = 0; i+1 < n + m; ++i) {
        b[i+1] = b[i] * wp;
        if (i < n) wpow[i] = wp;
        wp *= w;
    }

    a[n-1] = b[n-1].inv();
    for (int i = n-2; i >= 0; --i) {
        a[i] = a[i+1] * wpow[i];
    }
    for (int i = 0; i < n; ++i) a[i] *= f[i];
    std::reverse(a.begin(), a.end());

    auto c = convolve(a, b);
    std::vector<T> g(m);
    for (int i = 0; i < m; ++i) g[i] = c[n-1 + i] / b[i];
    return g;
}

// Returns `g` such that `f(x + c) = g(x)`.
template <class T>
std::vector<T> taylor_shift(const std::vector<T>& f, T c) {
    const int n = f.size();
    std::vector<T> fact(n), ifact(n);
    fact[0] = 1;
    for (int i = 1; i < n; ++i) fact[i] = i * fact[i-1];
    ifact[n-1] = fact[n-1].inv();
    for (int i = n-1; i > 0; --i) ifact[i-1] = i * ifact[i];

    std::vector<T> A(n), B(n);
    T cpow(1);
    for (int i = 0; i < n; ++i) {
        A[i] = fact[n-1-i] * f[n-1-i];
        B[i] = cpow * ifact[i];
        cpow *= c;
    }
    std::vector<T> C = convolve(A, B);
    std::vector<T> g(n);
    for (int i = 0; i < n; ++i) g[i] = ifact[i] * C[n-1-i];
    return g;
}

// Evaluates polynomials at fixed points x[0]..x[n-1].
// Bostan-Lecerf-Schost transposed evaluation.
// O(n log^2 n) construction, O((n+m) log (n+m) + n log^2 n) per query.
template <class T>
struct multipoint_evaluation {
private:
    int n;
    std::vector<std::vector<T>> q;

    void build_segtree(int i, int s, int e, const std::vector<T>& x) {
        if (s+1 == e) {
            q[i] = { 1, -x[s] };
            return;
        }
        int m = (s + e)/2;
        build_segtree(2*i, s, m, x);
        build_segtree(2*i + 1, m, e, x);
        q[i] = convolve(q[2*i], q[2*i + 1]);
    }

    std::vector<T> middle_product(const std::vector<T>& a, std::vector<T> b, size_t k) {
        size_t d = b.size() - 1;
        std::reverse(b.begin(), b.end());
        auto c = convolve(a, b);
        if (c.size() < d + k) c.resize(d + k);
        return std::vector<T>(c.begin() + d, c.begin() + d + k);
    }

    void evaluate_recurse(int i, int s, int e, const std::vector<T>& w, std::vector<T>& y) {
        if (s+1 == e) {
            y[s] = w[0];
            return;
        }
        int m = (s + e)/2;
        evaluate_recurse(2*i, s, m, middle_product(w, q[2*i + 1], m - s), y);
        evaluate_recurse(2*i + 1, m, e, middle_product(w, q[2*i], e - m), y);
    }

public:
    multipoint_evaluation(const std::vector<T>& x) : n(x.size()) {
        if (n == 0) return;
        size_t sz = 1; while (sz < x.size()) sz *= 2;
        q.resize(2 * sz);
        build_segtree(1, 0, n, x);
    }

    std::vector<T> evaluate(const std::vector<T>& f) {
        std::vector<T> y(n);
        if (n == 0 || f.empty()) return y;

        auto c = formal_power_series_inv(q[1], f.size());
        evaluate_recurse(1, 0, n, middle_product(f, c, n), y);
        return y;
    }
};

// Interpolates points (x[0],y[0])..(x[n-1],y[n-1]) with degree-n polynomial.
// O(n log^2 n) construction (fixed x), O(n log^2 n) per query.
template <class T>
struct polynomial_interpolation {
private:
    int n;
    std::vector<std::vector<T>> q;
    std::vector<T> qdx;

    void build_segtree(int i, int s, int e, const std::vector<T>& x) {
        if (s+1 == e) {
            q[i] = { -x[s], 1 };
            return;
        }
        int m = (s + e)/2;
        build_segtree(2*i, s, m, x);
        build_segtree(2*i + 1, m, e, x);
        q[i] = convolve(q[2*i], q[2*i + 1]);
    }

    std::vector<T> interpolate_recurse(int i, int s, int e, const std::vector<T>& w) {
        if (s+1 == e) return { w[s] };
        int m = (s + e)/2;
        auto fL = interpolate_recurse(2*i, s, m, w);
        auto fR = interpolate_recurse(2*i + 1, m, e, w);
        fL = convolve(fL, q[2*i + 1]);
        fR = convolve(fR, q[2*i]);
        // fL.size() == fR.size()
        for (size_t i = 0; i < fL.size(); ++i) fL[i] += fR[i];
        return fL;
    }

public:
    polynomial_interpolation(const std::vector<T>& x) : n(x.size()) {
        if (n == 0) return;
        size_t sz = 1; while (sz < x.size()) sz *= 2;
        q.resize(2 * sz);
        build_segtree(1, 0, n, x);

        std::vector<T> qd = q[1];
        for (int i = 1; i <= n; ++i) qd[i-1] = qd[i] * i;
        qd.pop_back();
        multipoint_evaluation mpe(x);
        qdx = mpe.evaluate(qd);
    }

    std::vector<T> interpolate(const std::vector<T>& y) {
        assert((int)y.size() == n);
        std::vector<T> w(n);
        for (int i = 0; i < n; ++i) w[i] = y[i] / qdx[i];
        return interpolate_recurse(1, 0, n, w);
    }
};
