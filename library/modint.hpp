#pragma once
#include<cassert>
#include<iostream>

// Arithmetic modulo compile-time prime MOD.
template <int MOD>
struct modint {
    static_assert(1 <= MOD && MOD < (1 << 30), "MOD must fit so that 2*MOD < 2^31");
    int val = 0;

    constexpr modint() = default;
    constexpr modint(long long v) : val(int(v % MOD)) { if (val < 0) val += MOD; }
    static constexpr int mod() { return MOD; }

    constexpr modint pow(long long e) const {
        modint x = *this, y = 1;
        if (e < 0) x = x.inv(), e = -e;
        for (; e; e >>= 1, x *= x) if (e & 1) y *= x;
        return y;
    }
    constexpr modint inv() const { return pow(MOD - 2); }  // requires prime MOD

    constexpr modint& operator+=(modint o) { if ((val += o.val) >= MOD) val -= MOD; return *this; }
    constexpr modint& operator-=(modint o) { if ((val -= o.val) < 0) val += MOD; return *this; }
    constexpr modint& operator*=(modint o) { val = int((long long)(val) * o.val % MOD); return *this; }
    constexpr modint& operator/=(modint o) { return *this *= o.inv(); }
    constexpr modint operator-() const { return modint() - *this; }

    // Hidden friends: both operands convert implicitly, so `1 + x` works too
    friend constexpr modint operator+(modint a, modint b) { return a += b; }
    friend constexpr modint operator-(modint a, modint b) { return a -= b; }
    friend constexpr modint operator*(modint a, modint b) { return a *= b; }
    friend constexpr modint operator/(modint a, modint b) { return a /= b; }
    friend constexpr bool operator==(modint a, modint b) { return a.val == b.val; }
    friend constexpr bool operator!=(modint a, modint b) { return a.val != b.val; }

    friend std::istream& operator>>(std::istream& is, modint& x) { long long v; is >> v; x = v; return is; }
    friend std::ostream& operator<<(std::ostream& os, modint x) { return os << x.val; }
};

// Arithmetic modulo runtime prime. Call set_mod() before use.
// Distinct `id`s have independent moduli.
template <int id>
struct dynamic_modint {
    int val = 0;

    dynamic_modint() = default;
    dynamic_modint(long long v) : val(int(v % mod())) { if (val < 0) val += md; }
    static void set_mod(int m) {
        assert(1 <= m && m < (1 << 30) && "mod must fit so that 2*mod < 2^31");
        md = m;
    }
    static int mod() { assert(md && "set_mod() not called"); return md; }

    dynamic_modint pow(long long e) const {
        dynamic_modint x = *this, y = 1;
        if (e < 0) x = x.inv(), e = -e;
        for (; e; e >>= 1, x *= x) if (e & 1) y *= x;
        return y;
    }
    dynamic_modint inv() const { return pow(mod() - 2); }  // requires prime mod

    dynamic_modint& operator+=(dynamic_modint o) { if ((val += o.val) >= md) val -= md; return *this; }
    dynamic_modint& operator-=(dynamic_modint o) { if ((val -= o.val) < 0) val += md; return *this; }
    dynamic_modint& operator*=(dynamic_modint o) { val = int((long long)(val) * o.val % mod()); return *this; }
    dynamic_modint& operator/=(dynamic_modint o) { return *this *= o.inv(); }
    dynamic_modint operator-() const { return dynamic_modint() - *this; }

    friend dynamic_modint operator+(dynamic_modint a, dynamic_modint b) { return a += b; }
    friend dynamic_modint operator-(dynamic_modint a, dynamic_modint b) { return a -= b; }
    friend dynamic_modint operator*(dynamic_modint a, dynamic_modint b) { return a *= b; }
    friend dynamic_modint operator/(dynamic_modint a, dynamic_modint b) { return a /= b; }
    friend bool operator==(dynamic_modint a, dynamic_modint b) { return a.val == b.val; }
    friend bool operator!=(dynamic_modint a, dynamic_modint b) { return a.val != b.val; }

    friend std::istream& operator>>(std::istream& is, dynamic_modint& x) { long long v; is >> v; x = v; return is; }
    friend std::ostream& operator<<(std::ostream& os, dynamic_modint x) { return os << x.val; }

private:
    static inline int md = 0;
};
