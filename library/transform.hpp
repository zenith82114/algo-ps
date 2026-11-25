#pragma once
#include<algorithm>
#include<array>
#include<cassert>
#include<cmath>
#include<complex>
#include<utility>
#include<vector>
#include"modint.hpp"

// Fast Fourier transform over complex<double>.
struct fft {
    using cpx = std::complex<double>;

    static void transform(std::vector<cpx>& f, bool inverse) {
        const int n = f.size();
        assert((n & (n-1)) == 0);
        if (n <= 1) return;

        for (int i = 1, j = 0; i < n; ++i) {
            int bit = n>>1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) std::swap(f[i], f[j]);
        }

        const std::vector<cpx>& rt = roots(n);
        for (int k = 1; k < n; k <<= 1) {
            for (int s = 0; s < n; s += 2*k) {
                for (int i = s, j = s + k; i < s + k; ++i, ++j) {
                    cpx a = f[i], b = f[j] * rt[k + i - s];
                    f[i] = a + b;
                    f[j] = a - b;
                }
            }
        }

        // IDFT(f)[j] = DFT(f)[-j mod n] / n
        if (inverse) {
            std::reverse(f.begin() + 1, f.end());
            for (cpx& x : f) x /= n;
        }
    }

private:
    // rt[m + j] = exp(i * PI * j/m) for every power-of-two m and 0 <= j < m
    static const std::vector<cpx>& roots(int n) {
        static std::vector<cpx> rt(2, 1);
        static const long double PI = std::acos(-1.0L);
        for (int m = rt.size(); m < n; m <<= 1) {
            rt.resize(2*m);
            for (int j = 0; j < m; ++j) rt[m + j] = std::polar(1.0L, PI * j/m);
        }
        return rt;
    }
};

// Number-theoretic transform over modint<MOD>.
// MOD must be a prime of form c * 2^k + 1 with primitive root G.
template <unsigned MOD, int G = 3>
struct ntt {
    using mint = modint<MOD>;
    static constexpr int RANK = __builtin_ctz(MOD - 1);     // max transform size is 2^RANK
    static_assert(mint(G).pow((MOD - 1) / 2) == MOD - 1);   // G must be a primitive root of MOD

    static void transform(std::vector<mint>& f, bool inverse) {
        const int n = f.size();
        assert((n & (n-1)) == 0 && n <= (1 << RANK));
        if (n <= 1) return;

        for (int i = 1, j = 0; i < n; ++i) {
            int bit = n>>1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) std::swap(f[i], f[j]);
        }

        const auto& rt = roots();
        for (int k = 1, idx = 1; k < n; k <<= 1, ++idx) {
            const mint w = rt[idx];
            for (int s = 0; s < n; s += 2*k) {
                mint z = 1;
                for (int i = s, j = s + k; i < s + k; ++i, ++j) {
                    mint a = f[i], b = f[j] * z;
                    f[i] = a + b;
                    f[j] = a - b;
                    z *= w;
                }
            }
        }

        // INTT(f)[j] = NTT(f)[-j mod n] / n
        if (inverse) {
            std::reverse(f.begin() + 1, f.end());
            const mint inv_n = mint(n).inv();
            for (mint& x : f) x *= inv_n;
        }
    }

private:
    // rt[k]: primitive 2^k-th root of unity
    static const std::array<mint, RANK + 1>& roots() {
        static const auto rt = [] {
            std::array<mint, RANK + 1> rt;
            rt[RANK] = mint(G).pow((MOD - 1) >> RANK);
            for (int i = RANK; i > 0; --i) rt[i - 1] = rt[i] * rt[i];
            return rt;
        }();
        return rt;
    }
};

template <class T>
void walsh_hadamard_transform(std::vector<T>& f, bool inverse) {
    const int n = f.size();
    assert((n & (n-1)) == 0);
    if (n <= 1) return;

    for (int k = 1; k < n; k <<= 1) {
        for (int i = 0; i < n; i += 2*k) {
            for (int j = 0; j < k; ++j) {
                T a = f[i + j], b = f[i + j + k];
                f[i + j] = a + b;
                f[i + j + k] = a - b;
            }
        }
    }

    if (inverse) for (T& x : f) x /= n;
}

// In-place transform g[y] <- sum_{x & y = y} f[x].
template <class T>
void superset_zeta_transform(std::vector<T>& f, bool inverse) {
    const int n = f.size();
    T sign(inverse ? -1 : +1);

    for (int bit = 1; bit < n; bit <<= 1) {
        for (int mask = 0; mask < n; ++mask) {
            if (!(mask & bit)) f[mask] += sign * f[mask | bit];
        }
    }
}

// In-place transform g[y] <- sum_{x & y = x} f[x].
template <class T>
void subset_zeta_transform(std::vector<T>& f, bool inverse) {
    const int n = f.size();
    if (inverse) {
        for (int bit = 1; bit < n; bit <<= 1) {
            for (int mask = 0; mask < n; ++mask) {
                if (mask & bit) f[mask] -= f[mask ^ bit];
            }
        }
    } else {
        for (int bit = 1; bit < n; bit <<= 1) {
            for (int mask = 0; mask < n; ++mask) {
                if (mask & bit) f[mask] += f[mask ^ bit];
            }
        }
    }
}

// In-place transform g[y] <- sum_{y divides x} f[x].
// f[0] is untouched and ignored (1-index).
template <class T>
void multiple_zeta_transform(std::vector<T>& f, bool inverse) {
    assert(!f.empty());
    const int n = f.size() - 1;

    if (inverse) {
        for (int i = n; i >= 1; --i) {
            for (int j = 2*i; j <= n; j += i) f[i] -= f[j];
        }
    }
    else {
        for (int i = 1; i <= n; ++i) {
            for (int j = 2*i; j <= n; j += i) f[i] += f[j];
        }
    }
}

// In-place transform g[y] <- sum_{x divides y} f[x].
// f[0] is untouched and ignored (1-index).
template <class T>
void divisor_zeta_transform(std::vector<T>& f, bool inverse) {
    assert(!f.empty());
    const int n = f.size() - 1;

    if (inverse) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 2*i; j <= n; j += i) f[j] -= f[i];
        }
    }
    else {
        for (int i = n; i >= 1; --i) {
            for (int j = 2*i; j <= n; j += i) f[j] += f[i];
        }
    }
}
