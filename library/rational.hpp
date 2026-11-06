#pragma once
#include<cassert>
#include<climits>
#include<compare>
#include<iostream>

// Exact fraction p/q, kept normalized: q > 0 and gcd(p, q) = 1 (so 0 is 0/1).
// Intermediates use __int128; the reduced result must fit in long long.
struct rational {
    long long p = 0, q = 1;

    constexpr rational() = default;
    constexpr rational(long long p, long long q = 1) { set(p, q); }

    explicit constexpr operator double() const { return double(p) / double(q); }
    explicit constexpr operator long double() const { return (long double)(p) / (long double)(q); }

    constexpr long long floor() const { return p >= 0 ? p / q : -((-p + q - 1) / q); }
    constexpr long long ceil() const { return p >= 0 ? (p + q - 1) / q : -(-p / q); }
    constexpr rational inv() const { assert(p != 0 && "inverse of zero"); return rational(q, p); }

    constexpr rational& operator+=(rational o) {
        long long g = gcd(q, o.q);
        set((__int128)(p) * (o.q / g) + (__int128)(o.p) * (q / g), (__int128)(q / g) * o.q);
        return *this;
    }
    constexpr rational& operator-=(rational o) {
        long long g = gcd(q, o.q);
        set((__int128)(p) * (o.q / g) - (__int128)(o.p) * (q / g), (__int128)(q / g) * o.q);
        return *this;
    }
    constexpr rational& operator*=(rational o) {
        long long g1 = gcd(p, o.q), g2 = gcd(o.p, q);
        set((__int128)(p / g1) * (o.p / g2), (__int128)(q / g2) * (o.q / g1));
        return *this;
    }
    constexpr rational& operator/=(rational o) { return *this *= o.inv(); }
    constexpr rational operator-() const { rational r; r.set(-(__int128)(p), q); return r; }
    constexpr rational operator+() const { return *this; }

    // Hidden friends: int / long long operands convert implicitly
    friend constexpr rational operator+(rational a, rational b) { return a += b; }
    friend constexpr rational operator-(rational a, rational b) { return a -= b; }
    friend constexpr rational operator*(rational a, rational b) { return a *= b; }
    friend constexpr rational operator/(rational a, rational b) { return a /= b; }
    friend constexpr bool operator==(rational a, rational b) { return a.p == b.p && a.q == b.q; }
    friend constexpr std::strong_ordering operator<=>(rational a, rational b) {
        __int128 l = (__int128)(a.p) * b.q, r = (__int128)(b.p) * a.q;
        return l < r ? std::strong_ordering::less : l > r ? std::strong_ordering::greater : std::strong_ordering::equal;
    }

    friend std::istream& operator>>(std::istream& is, rational& x) { long long p, q = 1; is >> p; if (is.peek() == '/') is.ignore(), is >> q; x = rational(p, q); return is; }
    friend std::ostream& operator<<(std::ostream& os, rational x) { return x.q == 1 ? os << x.p : os << x.p << '/' << x.q; }

private:
    static constexpr __int128 abs128(__int128 x) { return x < 0 ? -x : x; }
    static constexpr long long gcd(__int128 a, __int128 b) {
        a = abs128(a), b = abs128(b);
        while (b) { __int128 t = a % b; a = b; b = t; }
        return (long long)(a);
    }

    constexpr void set(__int128 a, __int128 b) {
        assert(b != 0 && "zero denominator");
        if (b < 0) a = -a, b = -b;
        __int128 g = abs128(a), h = b;
        while (h) { __int128 t = g % h; g = h; h = t; }
        a /= g, b /= g;
        assert(a >= LLONG_MIN && a <= LLONG_MAX && b <= LLONG_MAX && "rational overflow");
        p = (long long)(a), q = (long long)(b);
    }
};
