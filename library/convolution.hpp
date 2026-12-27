#pragma once
#include<algorithm>
#include<cassert>
#include<cmath>
#include<vector>
#include"transform.hpp"

// Convolutions h[k] = sum_{i + j = k} f[i] * g[j]. An empty input gives an empty result.

namespace convolution_detail {
constexpr size_t NAIVE_THRESHOLD = 32;  // naive when min(|f|, |g|) <= this
constexpr int MIN_NTT_RANK = 20;        // NTT only when 2^this divides MOD - 1

template <class T>
std::vector<T> naive(const std::vector<T>& f, const std::vector<T>& g) {
    std::vector<T> h(f.size() + g.size() - 1);
    for (size_t i = 0; i < f.size(); ++i)
    for (size_t j = 0; j < g.size(); ++j) h[i + j] += f[i] * g[j];
    return h;
}

inline size_t next_pow2(size_t n) {
    size_t sz = 1; while (sz < n) sz *= 2;
    return sz;
}
}  // namespace convolution_detail

inline std::vector<long long> convolve_mod(const std::vector<long long>& f, const std::vector<long long>& g, long long mod = 0);

// Modulo a compile-time prime `MOD`, e.g. `convolve(a, b)` or `convolve<11>(a, b)`.
// Uses NTT when `G` is a quadratic non-residue of `MOD` (true for a primitive root)
// and `MOD` - 1 is divisible by 2^MIN_NTT_RANK;
// otherwise (non-NTT-friendly MOD, e.g. 1e9+7) falls back to `convolve_mod`.
// The choice is made at compile time so that bundle.py can drop the unused path.
// With NTT, the result size rounded up to a power of two must divide `MOD` - 1 (asserted).
template <int G = 3, unsigned MOD>
std::vector<modint<MOD>> convolve(std::vector<modint<MOD>> f, std::vector<modint<MOD>> g) {
    using namespace convolution_detail;
    using mint = modint<MOD>;
    if (f.empty() || g.empty()) return {};
    const size_t n = f.size() + g.size() - 1;
    if (std::min(f.size(), g.size()) <= NAIVE_THRESHOLD) return naive(f, g);

    const size_t sz = next_pow2(n);
    constexpr bool ntt_ok = MOD > 2 && __builtin_ctz(MOD - 1) >= MIN_NTT_RANK
        && mint(G).pow((MOD - 1) / 2) == MOD - 1;
    if constexpr (ntt_ok) {
        f.resize(sz), g.resize(sz);
        ntt<MOD, G>::transform(f, false), ntt<MOD, G>::transform(g, false);
        for (size_t i = 0; i < sz; ++i) f[i] *= g[i];
        ntt<MOD, G>::transform(f, true);
        f.resize(n);
        return f;
    } else {
        auto to_ll = [](const std::vector<mint>& v) {
            std::vector<long long> w(v.size());
            for (size_t i = 0; i < v.size(); ++i) w[i] = v[i].val;
            return w;
        };
        const auto h_ll = convolve_mod(to_ll(f), to_ll(g), MOD);
        std::vector<mint> h(n);
        for (size_t i = 0; i < n; ++i) h[i].val = int(h_ll[i]);
        return h;
    }
}

// Over the integers, via FFT.
// Exact while every result coefficient stays < ~1e14 in magnitude.
inline std::vector<long long> convolve(const std::vector<long long>& f, const std::vector<long long>& g) {
    using namespace convolution_detail;
    using cpx = fft::cpx;
    if (f.empty() || g.empty()) return {};
    const size_t n = f.size() + g.size() - 1;
    if (std::min(f.size(), g.size()) <= NAIVE_THRESHOLD) return naive(f, g);

    const size_t sz = next_pow2(n);
    std::vector<cpx> cf(f.begin(), f.end()); cf.resize(sz);
    std::vector<cpx> cg(g.begin(), g.end()); cg.resize(sz);
    fft::transform(cf, false), fft::transform(cg, false);
    for (size_t i = 0; i < sz; ++i) cf[i] *= cg[i];
    fft::transform(cf, true);

    std::vector<long long> h(n);
    for (size_t i = 0; i < n; ++i) h[i] = std::llround(cf[i].real());
    return h;
}

namespace convolution_detail {
constexpr unsigned P1 = 754'974'721, G1 = 11;  // 45 * 2^24 + 1
constexpr unsigned P2 = 167'772'161, G2 = 3;   //  5 * 2^25 + 1
constexpr unsigned P3 = 469'762'049, G3 = 3;   //  7 * 2^26 + 1

// Convolution of the residues of f, g modulo mod (of f, g themselves if mod == 0),
// computed modulo the prime P.
template <unsigned P, int G>
std::vector<modint<P>> convolve_residues
(const std::vector<long long>& f, const std::vector<long long>& g, long long mod) {
    auto lift = [mod](const std::vector<long long>& v) {
        std::vector<modint<P>> w(v.size());
        for (size_t i = 0; i < v.size(); ++i) w[i] = mod ? (v[i] % mod + mod) % mod : v[i];
        return w;
    };
    return convolve<G>(lift(f), lift(g));
}
}  // namespace convolution_detail

// Via NTT over three primes and CRT. Inputs may be any long long.
// Transform size is limited to 2^24 (n + m - 1 <= 2^24).
// - mod >= 1: modulo an arbitrary mod; results in [0, mod).
//   Exact while min(|f|, |g|) * (mod-1)^2 < P1*P2*P3 (about 2^85.6),
//   e.g. mod <= 2^32 for inputs up to 2^21; mod <= 2^30 for any size the transform allows.
// - mod == 0: over the integers, exactly (signed results).
//   Requires min(|f|, |g|) * max|f[i]| * max|g[j]| <= (P1*P2*P3 - 1) / 2 (about 2^84.6),
//   e.g. lengths and values all up to 1e6 (results up to 1e18).
inline std::vector<long long> convolve_mod(const std::vector<long long>& f, const std::vector<long long>& g, long long mod) {
    using namespace convolution_detail;
    if (f.empty() || g.empty()) return {};
    assert(0 <= mod);
    __extension__ typedef __int128 i128;
    const i128 P = (i128)P1 * P2 * P3;
    const i128 len = std::min(f.size(), g.size());
    if (mod) assert((i128)(mod-1) * (mod-1) <= (P-1) / len);
    else {
        auto max_abs = [](const std::vector<long long>& v) {
            i128 m = 0;
            for (long long x : v) m = std::max(m, x < 0 ? -(i128)x : (i128)x);
            return m;
        };
        assert(max_abs(f) * max_abs(g) <= (P-1) / 2 / len);
    }

    const auto h1 = convolve_residues<P1, G1>(f, g, mod);
    const auto h2 = convolve_residues<P2, G2>(f, g, mod);
    const auto h3 = convolve_residues<P3, G3>(f, g, mod);

    // Garner: x = r1 + t2*P1 + t3*P1*P2 with 0 <= x < P1*P2*P3
    using m2 = modint<P2>;
    using m3 = modint<P3>;
    constexpr m2 inv_p1 = m2(P1).inv();
    constexpr m3 inv_p1p2 = m3((long long)P1 * P2).inv();

    std::vector<long long> h(h1.size());
    for (size_t i = 0; i < h.size(); ++i) {
        const int r1 = h1[i].val;
        const int t2 = ((m2(h2[i].val) - m2(r1)) * inv_p1).val;
        const int t3 = ((m3(h3[i].val) - m3(r1) - m3(t2) * m3(P1)) * inv_p1p2).val;
        const i128 x = r1 + (i128)t2 * P1 + (i128)t3 * P1 * P2;
        h[i] = (long long)(mod ? x % mod : x > P/2 ? x - P : x);
    }
    return h;
}

// Modulo the runtime mod of dynamic_modint<id>, which need not be NTT-friendly (or prime).
// Uses convolve_mod, so the same bound applies:
// exact while min(|f|, |g|) * (mod-1)^2 < P1*P2*P3 (about 5.95e25),
// e.g. min(|f|, |g|) < ~5.9e5 for mod ~ 1e10.
template <int id>
std::vector<dynamic_modint<id>> convolve(const std::vector<dynamic_modint<id>>& f, const std::vector<dynamic_modint<id>>& g) {
    using namespace convolution_detail;
    using mint = dynamic_modint<id>;
    if (f.empty() || g.empty()) return {};
    if (std::min(f.size(), g.size()) <= NAIVE_THRESHOLD) return naive(f, g);

    auto to_ll = [](const std::vector<mint>& v) {
        std::vector<long long> w(v.size());
        for (size_t i = 0; i < v.size(); ++i) w[i] = v[i].val;
        return w;
    };
    const auto h_ll = convolve_mod(to_ll(f), to_ll(g), mint::mod());
    std::vector<mint> h(h_ll.size());
    for (size_t i = 0; i < h.size(); ++i) h[i].val = h_ll[i];
    return h;
}

// Bitwise xor/and/or convolutions h[k] = sum_{i xor/and/or j = k} f[i] * g[j].
// f.size() and g.size() must be the same power of two, unless one of them is empty.

template <class T>
std::vector<T> convolve_bitwise_xor(std::vector<T> f, std::vector<T> g) {
    if (f.empty() || g.empty()) return {};
    size_t n = f.size();
    assert(n == g.size() && (n & (n-1)) == 0);

    walsh_hadamard_transform(f, false);
    walsh_hadamard_transform(g, false);
    for (size_t i = 0; i < n; ++i) f[i] *= g[i];
    walsh_hadamard_transform(f, true);
    return f;
}

template <class T>
std::vector<T> convolve_bitwise_and(std::vector<T> f, std::vector<T> g) {
    if (f.empty() || g.empty()) return {};
    size_t n = f.size();
    assert(n == g.size() && (n & (n-1)) == 0);

    superset_zeta_transform(f, false);
    superset_zeta_transform(g, false);
    for (size_t i = 0; i < n; ++i) f[i] *= g[i];
    superset_zeta_transform(f, true);
    return f;
}

template <class T>
std::vector<T> convolve_bitwise_or(std::vector<T> f, std::vector<T> g) {
    if (f.empty() || g.empty()) return {};
    size_t n = f.size();
    assert(n == g.size() && (n & (n-1)) == 0);

    subset_zeta_transform(f, false);
    subset_zeta_transform(g, false);
    for (size_t i = 0; i < n; ++i) f[i] *= g[i];
    subset_zeta_transform(f, true);
    return f;
}

// Subset convolution h[k] = sum_{i&j=0 and i|j=k} f[i] * g[j].
// f.size() and g.size() must be the same power of two, unless one of them is empty.
template <class T>
std::vector<T> convolve_subset(std::vector<T> f, std::vector<T> g) {
    if (f.empty() || g.empty()) return {};
    size_t n = f.size();
    assert(n == g.size() && (n & (n-1)) == 0);
    size_t lgn = 0; while ((1u << lgn) < n) ++lgn;

    // transposed for memory locality
    std::vector<std::vector<T>> F(n, std::vector<T>(lgn + 1, 0));
    std::vector<std::vector<T>> G(n, std::vector<T>(lgn + 1, 0));
    std::vector<std::vector<T>> H(n, std::vector<T>(lgn + 1, 0));

    for (size_t x = 0; x < n; ++x) {
        F[x][__builtin_popcount(x)] = f[x];
        G[x][__builtin_popcount(x)] = g[x];
    }
    // subset zeta transform column(rank)-wise
    for (size_t bit = 1; bit < n; bit <<= 1) {
        for (size_t mask = 0; mask < n; ++mask) if (mask & bit) {
            auto &Fm = F[mask], &Gm = G[mask];
            const auto &Fs = F[mask ^ bit], &Gs = G[mask ^ bit];
            for (size_t r = 0; r <= lgn; ++r) Fm[r] += Fs[r];
            for (size_t r = 0; r <= lgn; ++r) Gm[r] += Gs[r];
        }
    }

    for (size_t x = 0; x < n; ++x) {
        const size_t p = __builtin_popcount(x);
        const auto &Fi = F[x], &Gi = G[x];
        auto &Hi = H[x];

        // H[x][r] that r < popcount(x) are useless
        for (size_t r = p; r <= lgn; ++r) {
            // F[x][r], G[x][r] are zero whenever r > popcount(x)
            for (size_t s = r - p; s <= p; ++s) Hi[r] += Fi[s] * Gi[r - s];
        }
    }
    // inverse subset zeta transform column(rank)-wise
    for (size_t bit = 1; bit < n; bit <<= 1) {
        for (size_t mask = 0; mask < n; ++mask) if (mask & bit) {
            auto &Hm = H[mask];
            const auto &Hs = H[mask ^ bit];
            for (size_t r = 0; r <= lgn; ++r) Hm[r] -= Hs[r];
        }
    }

    std::vector<T> h(n);
    for (size_t x = 0; x < n; ++x) h[x] = H[x][__builtin_popcount(x)];
    return h;
}

// GCD/LCM convolutions h[k] = sum_{GCD/LCM(i,j) = k} f[i] * g[j].
// f.size() and g.size() must be the same power of two, unless one of them is empty.
// Only indices >= 1 matter; f[0] and g[0] are untouched and ignored.

template <class T>
std::vector<T> convolve_gcd(std::vector<T> f, std::vector<T> g) {
    if (f.empty() || g.empty()) return {};
    size_t n = f.size();
    assert(n == g.size());

    multiple_zeta_transform(f, false);
    multiple_zeta_transform(g, false);
    for (size_t i = 1; i < n; ++i) f[i] *= g[i];
    multiple_zeta_transform(f, true);
    return f;
}

template <class T>
std::vector<T> convolve_lcm(std::vector<T> f, std::vector<T> g) {
    if (f.empty() || g.empty()) return {};
    size_t n = f.size();
    assert(n == g.size());

    divisor_zeta_transform(f, false);
    divisor_zeta_transform(g, false);
    for (size_t i = 1; i < n; ++i) f[i] *= g[i];
    divisor_zeta_transform(f, true);
    return f;
}
