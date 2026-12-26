#pragma once
#include<algorithm>
#include<cassert>
#include<cmath>
#include<numeric>
#include<random>
#include<unordered_map>
#include<utility>
#include<vector>

template <class T> struct _wider;
template<> struct _wider<int> { using type = long long; };
template<> struct _wider<long long> { using type = __int128; };

// Returns the largest integer `y` such that `y^2 <= x`.
long long isqrt(long long x) {
    assert(x >= 0);
    long long r = (long long)sqrtl((long double)x);
    // fix up rounding error; division avoids overflow near LLONG_MAX
    while (r > 0 && r > x / r) --r;
    while (r + 1 <= x / (r + 1)) ++r;
    return r;
}

// Returns the sequence { floor(n/i) : i = 1..n } in run-length format (<value, length>).
std::vector<std::pair<long long, long long>> enumerate_quotients(long long n) {
    std::vector<std::pair<long long, long long>> quotients;

    for (long long i = 1, j = 1; i <= n; i = j + 1) {
        j = n / (n / i);
        quotients.emplace_back(n / i, j - i + 1);
    }

    return quotients;
}

template <class T>
T reduce_mod(long long x, T mod) {
    assert(mod > 0);
    x %= mod;
    if (x < 0) x += mod;
    return (T)x;
}

// a, b must be in [0, mod).
template <class T>
T mul_mod(T a, T b, T mod) {
    return (typename _wider<T>::type)a * b % mod;
}

template <class T>
T pow_mod(long long base, long long exp, T mod) {
    T res = 1, b = reduce_mod(base, mod);
    for (; exp; exp >>= 1) {
        if (exp & 1) res = mul_mod(res, b, mod);
        b = mul_mod(b, b, mod);
    }
    return res;
}

// a, mod must be coprime. This function does not test it.
template <class T>
T inv_mod(T a, T mod) {
    T b = mod, u = 1, v = 0;
    while (b) {
        T t = a / b;
        a -= t * b; std::swap(a, b);
        u -= t * v; std::swap(u, v);
    }
    return reduce_mod(u, mod);
}

// a, b must be in [0, mod).
template <class T>
T div_mod(T a, T b, T mod) {
    return mul_mod(a, inv_mod(b, mod), mod);
}

// Returns x such that x^2 = a (mod p). p must be a prime.
int sqrt_mod(int a, int p) {
    a = reduce_mod(a, p);
    if (a == 0) return 0;
    if (p == 2) return a;
    if (pow_mod(a, (p-1)/2, p) != 1) return -1; // quadratic nonresidue
    if (p%4 == 3) return pow_mod(a, (p+1)/4, p);

    int r = 0, s = p-1;
    while (~s & 1) ++r, s >>= 1;

    int n = 2;
    while (pow_mod(n, (p-1)/2, p) == 1) ++n;

    // Invariants:
    //      x^2 = a*b (mod p),
    //      z has order 2^m,
    //      b has order that divides 2^(m-1)
    int x = pow_mod(a, (s+1)/2, p);
    int z = pow_mod(n, s, p);
    int b = pow_mod(a, s, p);
    int m = r;
    while (b != 1) {
        int i = 0, y = b;
        while (y != 1) ++i, y = mul_mod(y, y, p);
        assert(i < m);

        y = z;
        for (int j = 0; j < m - i - 1; ++j) y = mul_mod(y, y, p);

        x = mul_mod(x, y, p);
        z = mul_mod(y, y, p);
        b = mul_mod(b, z, p);
        m = i;
    }

    return x;
}

// Returns the unique x in [0, prod(m)) with x = r[i] (mod m[i]) for all i.
// m must be pairwise coprime with product fitting in T.
template <class T>
T crt(const std::vector<T>& r, const std::vector<T>& m) {
    using W = typename _wider<T>::type;
    assert(r.size() == m.size());
    T x = 0, M = 1;
    // invariant: x is the solution mod M for the first i equations
    for (size_t i = 0; i < m.size(); ++i) {
        T Mi = reduce_mod(M, m[i]);
        assert(std::gcd(Mi, m[i]) == 1 && "moduli must be pairwise coprime");
        T d = reduce_mod((long long)reduce_mod(r[i], m[i]) - reduce_mod(x, m[i]), m[i]);
        T t = mul_mod(d, inv_mod(Mi, m[i]), m[i]);
        x += (W)M * t;  // < M * m[i], no overflow
        M *= m[i];
    }
    return x;
}

// Deterministic Miller-Rabin primality test for n < 2^64.
bool miller_rabin(long long n) {
    if (n == 1) return false;
    if (n == 2) return true;
    long long d = n - 1;
    int s = 0;
    while (~d & 1) d >>= 1, ++s;

    auto maybe_prime = [n, d, s](int a) {
        long long x = pow_mod(a, d, n);
        if (x == 1) return true;
        for (int i = 0; i < s; ++i) {
            if (x == n - 1) return true;
            x = mul_mod(x, x, n);
            if (x == 1) return false;
        }
        return false;
    };

    for (int a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        if (a % n == 0) continue;
        if (!maybe_prime(a)) return false;
    }
    return true;
}

namespace number_theory_detail {
std::default_random_engine rng;
std::uniform_int_distribution<long long> dist;

void factorize_into(long long n, std::vector<long long>& factors) {
    for (; n > 0 && ~n & 1; n >>= 1) factors.push_back(2);
    if (n <= 1) return;

    if (miller_rabin(n)) {
        factors.push_back(n);
        return;
    }

    const auto G = [] (long long x, long long c, long long n) {
        return (mul_mod(x, x, n) + c) % n;
    };

    long long p = 1;
    while (p == 1) {
        long long x = dist(rng) % n;
        long long y = x;
        long long c = dist(rng) % n;
        while (p == 1) {
            x = G(x, c, n);
            y = G(G(y, c, n), c, n);
            p = std::gcd(n, x > y ? x - y : y - x);
        }
        if (p == n) p = 1;
    }

    if (p != n) {
        factorize_into(p, factors);
        factorize_into(n / p, factors);
    }
    else {
        for (p = 3; p * p <= n; p += 2) {
            if (n % p == 0) {
                factors.push_back(p);
                factorize_into(n / p, factors);
                return;
            }
        }
        factors.push_back(n);
    }
}
} // namespace number_theory_detail

// Returns the sorted prime factors of n.
// Each factor will appear as many times as it divides n.
std::vector<long long> factorize(long long n) {
    std::vector<long long> factors;
    number_theory_detail::factorize_into(n, factors);
    std::sort(factors.begin(), factors.end());
    return factors;
}

// Returns distinct divisors of n in increasing order.
std::vector<long long> get_divisors(long long n) {
    std::vector<long long> factors = factorize(n);
    size_t m = factors.size();

    std::vector<long long> div { 1 };
    for (size_t i = 0, j = 1; i < m; i = j) {
        while (j < m && factors[i] == factors[j]) ++j;

        size_t old = div.size();
        for (size_t k = 0; k < old; ++k) {
            long long x = div[k];
            for (size_t t = i; t < j; ++t) {
                x *= factors[i];
                div.push_back(x);
            }
        }
    }

    std::sort(div.begin(), div.end());
    return div;
}

enum SieveFlags : unsigned { SIEVE_MU = 1, SIEVE_PHI = 2 };

// Linear sieve up to n (inclusive).
// Always computes the smallest prime factor table and sorted primes;
// mu and phi are computed only when requested in Flags, and left empty otherwise.
template <unsigned Flags = 0>
struct linear_sieve {
    std::vector<int> spf, primes, mu, phi;

    explicit linear_sieve(int n) : spf(n + 1) {
        constexpr bool with_mu = Flags & SIEVE_MU, with_phi = Flags & SIEVE_PHI;
        if constexpr (with_mu) { mu.assign(n + 1, 0); if (n >= 1) mu[1] = 1; }
        if constexpr (with_phi) { phi.assign(n + 1, 0); if (n >= 1) phi[1] = 1; }

        for (int i = 2; i <= n; ++i) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
                if constexpr (with_mu) mu[i] = -1;
                if constexpr (with_phi) phi[i] = i - 1;
            }
            for (int p : primes) {
                if (p > spf[i] || (long long)p * i > n) break;
                spf[p * i] = p;
                if constexpr (with_mu) mu[p * i] = (p == spf[i] ? 0 : -mu[i]);
                if constexpr (with_phi) phi[p * i] = phi[i] * (p == spf[i] ? p : p - 1);
            }
        }
    }
};

// Returns the smallest prime factor table and sorted primes up to n (inclusive).
std::pair<std::vector<int>, std::vector<int>> prime_sieve(int n) {
    linear_sieve s(n);
    return std::make_pair(std::move(s.spf), std::move(s.primes));
}

// Returns the Mobius function values up to n (inclusive).
std::vector<int> mobius_function(int n) {
    return linear_sieve<SIEVE_MU>(n).mu;
}

// Returns the Euler's totient function values up to n (inclusive).
std::vector<int> totient_function(int n) {
    return linear_sieve<SIEVE_PHI>(n).phi;
}

// Computes `\mu(n)` via `O(\sqrt{n})` factorization.
int mu_naive(int n) {
    if (n == 1) return 1;
    int res = 1;
    for (int p = 2; p*p <= n; ++p) {
        if (n%p == 0) {
            n /= p;
            if (n%p == 0) return 0;
            res = -res;
        }
    }
    if (n > 1) res = -res;
    return res;
}

// Computes `\phi(n)` via `O(\sqrt{n})` factorization.
int phi_naive(int n) {
    int res = n;
    for (int p = 2; p*p <= n; ++p) {
        if (n%p == 0) {
            res -= res/p;
            while (n%p == 0) n /= p;
        }
    }
    if (n > 1) res -= res/n;
    return res;
}

// Returns the smallest primitive root modulo a prime p.
long long primitive_root(long long p) {
    auto factors = factorize(p-1);
    std::sort(factors.begin(), factors.end());
    factors.erase(std::unique(factors.begin(), factors.end()), factors.end());

    for (long long g = 1; g < p; ++g) {
        bool ok = true;
        for (long long q : factors) {
            if (pow_mod(g, (p-1)/q, p) == 1) {
                ok = false; break;
            }
        }
        if (ok) return g;
    }
    return -1;
}

// Returns `\sum_{i=0}^{n-1} floor[(a*i + b) / m]`.
long long floor_linear_sum(int n, int m, int a, int b) {
    if (!a) return (long long)n*(b/m);
    if (a >= m || b >= m) {
        return (long long)n*(n-1)/2*(a/m) + (long long)n*(b/m) + floor_linear_sum(n, m, a%m, b%m);
    }

    long long k = ((long long)a*n + b)/m;
    return k*(n-1) - floor_linear_sum(k, a, m, m-b-1);
}

namespace number_theory_detail {
int power_tower_recurse(const std::vector<int>& a, int i, int phi_m) {
    if (i == (int)a.size() || phi_m == 1) return 1;

    int r = power_tower_recurse(a, i+1, phi_naive(phi_m));
    long long b = 1;
    for (int j = 0; j < r && b < phi_m; ++j) b *= a[i];
    if (b < phi_m) return b;
    return pow_mod(a[i], r, phi_m) + phi_m;
}
} // namespace number_theory_detail

// Returns `a[0]^(a[1]^(...)) mod m`, where the powers are resolved right to left.
int power_tower(const std::vector<int>& a, int m) {
    using namespace number_theory_detail;

    return pow_mod(a[0], power_tower_recurse(a, 1, phi_naive(m)), m);
}

// Returns the smallest e >= 0 that x^e = y (mod m), given that gcd(x, m) = 1. -1 if none.
long long discrete_log_coprime(long long x, long long y, long long m) {
    if (y == 1 || m == 1) return 0;

    long long B = 1; while (B*B < m) ++B;

    std::unordered_map<long long, long long> db;
    db.reserve(2*B + 1);
    db.max_load_factor(0.7);

    long long z = 1;
    for (long long r = 0; r < B; ++r) {
        db.emplace(z, r);
        z = mul_mod(z, x, m);
    }

    long long step = pow_mod(inv_mod(x, m), B, m);
    z = y;
    for (long long q = 0; q <= B; ++q) {
        if (auto it = db.find(z); it != db.end()) {
            return q*B + it->second;
        }
        z = mul_mod(z, step, m);
    }
    return -1;
}

// Returns the smallest e >= 0 that x^e = y (mod m). -1 if none.
long long discrete_log(long long x, long long y, long long m) {
    if (y == 1 || m == 1) return 0;

    // Invariant: c * x^{e-s} = y (mod m)
    long long c = 1, s = 0;
    while (true) {
        long long g = std::gcd(x, m);
        if (g == 1) break;
        if (c == y) return s;
        if (y % g > 0) return -1;

        m /= g;
        y /= g;
        c = mul_mod(c, x/g, m);
        ++s;
    }
    // now gcd(x, m) = 1, and also gcd(c, m) = 1
    y = mul_mod(y, inv_mod(c, m), m);
    long long e = discrete_log_coprime(x, y, m);
    return e == -1 ? -1 : (e + s);
}

// Supports multiple discrete log queries modulo fixed odd prime P.
// g must be a primitive root mod P.
struct discrete_log_fixed_mod {
    int P, g, M, sqrtP;
    std::vector<int> lg;

    discrete_log_fixed_mod(int P, int g) : P(P), g(g) {
        assert(P >= 3);
        assert(pow_mod(g, (P-1)/2, P) == P-1);

        M = P - 1;
        sqrtP = (int)std::sqrt(P) + 1;
        while ((long long)sqrtP * sqrtP < P) ++sqrtP;

        auto [spf, primes] = prime_sieve(sqrtP);
        const int B = std::max(1, (int)std::sqrt((double)M / primes.size()));
        const int K = (M + B-1) / B;

        lg.assign(sqrtP+1, -1);
        lg[1] = 0;

        // BSGS for primes
        std::unordered_map<int, int> db;
        db.reserve((size_t)(K * 1.4) + 10);
        db.max_load_factor(0.7);
        const int step = pow_mod(g, B, P);
        long long v = 1;
        for (int x = 0; x <= K; ++x) {
            db[(int)v] = x;
            v = v * step % P;
        }

        for (int p : primes) {
            v = p;
            for (int y = 0; y < B; ++y) {
                if (auto it = db.find((int)v); it != db.end()) {
                    lg[p] = reduce_mod((long long)B * it->second - y, M);
                    break;
                }
                v = v * g % P;
            }
            assert(lg[p] != -1);
        }

        // SPF transition for non-primes
        for (int x = 2; x <= sqrtP; ++x) if (spf[x] < x) {
            int p = spf[x];
            lg[x] = (lg[p] + lg[x / p]) % M;
        }
    }

    // Returns the smallest nonnegative integer y that g^y = x (mod P).
    int query(int x) {
        long long y = 0;

        while (x > sqrtP) {         // reduce to precomputed range [1..ceil(sqrt(P))]
            int k = P / x, r = P % x;

            if (r <= x - r) {       // log x = log r + M/2 - log k
                y += (M/2 - lg[k]);
                x = r;
            }
            else {                  // log x = log(x-r) - log(k+1)
                y -= lg[k+1];
                x -= r;
            }
            y %= M;
        }

        return reduce_mod(y + lg[x], M);
    }
};
