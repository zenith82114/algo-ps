#pragma once
#include<algorithm>
#include<cassert>
#include<vector>
#include"convolution.hpp"
#include"number_theory.hpp"

// Factorials over `mint` (`modint<MOD>` or `dynamic_modint<id>`).
// p = `mint::mod()` must be a prime.
// B is the block size for checkpoints and must divide p-1.
// O(B^2 + p/B log p/B) construction, O(B) per query.
// O(p/B) memory for checkpoints.
template <class mint, int B>
struct factorial_mod_prime {
private:
    int p = mint::mod();
    std::vector<mint> chkp;

public:
    factorial_mod_prime() {
        assert((p-1) % B == 0);
        int T = (p-1) / B;

        int sz = std::max(B, T);
        std::vector<mint> fact(sz+1), ifact(sz+1);
        fact[0] = 1;
        for (int i = 1; i <= sz; ++i) fact[i] = fact[i-1] * i;
        ifact[sz] = fact[sz].inv();
        for (int i = sz; i > 0; --i) ifact[i-1] = ifact[i] * i;

        std::vector<mint> h(B+1, 1);
        for (int i = 0; i <= B; ++i) {
            for (int j = 1; j <= B; ++j) h[i] *= (long long)i*B + j;
        }

        std::vector<mint> c(B+1);
        for (int i = 0; i <= B; ++i) {
            h[i] *= ifact[i];
            c[i] = (i&1) ? -ifact[i] : ifact[i];
        }
        c = convolve(h, c); c.resize(B+1);

        h.resize(T);
        std::copy(ifact.begin(), ifact.begin() + T, h.begin());
        h = convolve(h, c);

        chkp.resize(T+1);
        chkp[0] = 1;
        for (int i = 0; i < T; ++i) chkp[i+1] = chkp[i] * fact[i] * h[i];
    }

    mint operator()(int n) {
        assert(mint::mod() == p && "modulus changed since construction");
        assert(n < p);
        int q = n / B;
        mint res = chkp[q];
        for (int i = 1; i <= n % B; ++i) res *= q*B + i;
        return res;
    }
};

// Binomial coefficients over `mint` (`modint<MOD>` or `dynamic_modint<id>`).
// p = `mint::mod()` must be a prime.
// O(p) memory for factorial tables.
template <class mint>
struct binomial_mod_prime {
private:
    int p = mint::mod();
    std::vector<mint> fact{1}, ifact{1};

    void reserve(int n) {
        assert(mint::mod() == p && "modulus changed since construction");
        assert(n < p);
        int old = fact.size();
        if (n < old) return;
        n = std::max(n, std::min(2 * old, p-1));  // amortized doubling
        fact.resize(n+1), ifact.resize(n+1);
        for (int i = old; i <= n; i++) fact[i] = fact[i-1] * i;
        ifact[n] = fact[n].inv();
        for (int i = n; i > old; i--) ifact[i-1] = ifact[i] * i;
    }

    mint small(int n, int k) {
        reserve(n);
        return fact[n] * ifact[k] * ifact[n - k];
    }

public:
    // n < p: O(1) amortized.
    // n >= p: Lucas's theorem, O(log_p n).
    mint operator()(long long n, long long k) {
        if (k < 0 || n < k) return 0;
        if (n < p) return small(n, k);
        mint res = 1;
        for (; k; n /= p, k /= p) {
            int ni = n % p, ki = k % p;
            if (ni < ki) return 0;
            res *= small(ni, ki);
        }
        return res;
    }
};

// Binomial coefficients modulo fixed prime power q = p^a.
// O(q) memory.
struct binomial_mod_prime_power {
    int p, a, q;
    std::vector<int> factp, ifactp; // factorials (and inverses) skipping multiples of p

    binomial_mod_prime_power(int p, int a) : p(p), a(a) {
        q = 1;
        for (int i = 0; i < a; ++i) q *= p;

        factp.resize(q + 1);
        factp[0] = 1;
        for (int i = 1; i <= q; ++i) {
            factp[i] = mul_mod(factp[i-1], (i % p ? i : 1), q);
        }

        ifactp.resize(q + 1);
        ifactp[q] = inv_mod(factp[q], q);
        for (int i = q; i >= 1; --i) {
            ifactp[i-1] = mul_mod(ifactp[i], (i % p ? i : 1), q);
        }
    }

    int operator()(long long n, long long k) {
        if (k < 0 || n < k) return 0;

        long long x = n, y = k, z = n - k;
        int e = 0;
        int res = 1;

        while (x > 0) {
            res = mul_mod(res,  factp[x % q], q);
            res = mul_mod(res, ifactp[y % q], q);
            res = mul_mod(res, ifactp[z % q], q);
            if (x/q > y/q + z/q) res = mul_mod(res, factp[q], q);

            x /= p; y /= p; z /= p;
            e += x - y - z; // 0 or 1
        }

        if (e >= a) return 0;
        return mul_mod(res, pow_mod(p, e, q), q);
    }
};

// Binomial coefficients under fixed modulus m.
// O(sum(p^a)) memory over prime-power factors p^a of m.
struct binomial_mod {
private:
    int m;
    std::vector<binomial_mod_prime_power> binoms;

public:
    binomial_mod(int m) : m(m) {
        auto factors = factorize(m);
        std::sort(factors.begin(), factors.end());
        size_t sz = factors.size();
        for (size_t l = 0, r = 0; l < sz; l = r) {
            int p = factors[l];
            r = l+1;
            while (r < sz && factors[r] == p) ++r;
            binoms.emplace_back(p, r - l);
        }
    }

    int operator()(long long n, long long k) {
        size_t sz = binoms.size();
        std::vector<int> y(sz), q(sz);
        for (size_t i = 0; i < sz; ++i) {
            y[i] = binoms[i](n, k);
            q[i] = binoms[i].q;
        }
        return crt(y, q);
    }
};
