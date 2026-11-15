#pragma once
#include<algorithm>
#include<cassert>
#include<cmath>
#include<iostream>
#include<limits>
#include<random>
#include<set>
#include<tuple>
#include<type_traits>
#include<utility>
#include<vector>

inline constexpr double geo_eps = 1e-5;  // for FP only

// Sign of v, treating |v| <= geo_eps as zero for FP.
template <class S>
constexpr int sgn(S v) {
    if constexpr (std::is_floating_point_v<S>) return (v > geo_eps) - (v < -geo_eps);
    else return (v > 0) - (v < 0);
}

// Three-way compare, done in S to avoid overflow (e.g. cmp<long long>(a.x, b.x)).
template <class S>
constexpr int cmp(S a, S b) { return sgn(a - b); }

// Coordinates for vec2<int> should satisfy |x|, |y| <= ~1e9 so that differences fit in int
// and products (dot, cross, l2norm_squared) fit in long long.
template <class T>
struct vec2 {
    // Scalar type of products.
    using P = std::conditional_t<std::is_integral_v<T>, long long, T>;
    static constexpr bool is_fp = std::is_floating_point_v<T>;

    T x = 0, y = 0;

    constexpr vec2() = default;
    constexpr vec2(T x, T y) : x(x), y(y) {}

    constexpr vec2 operator-() const { return vec2(-x, -y); }

    constexpr vec2& operator+=(vec2 o) { x += o.x; y += o.y; return *this; }
    constexpr vec2& operator-=(vec2 o) { x -= o.x; y -= o.y; return *this; }
    constexpr vec2& operator*=(T c) { x *= c; y *= c; return *this; }
    constexpr vec2& operator/=(T c) {
        static_assert(is_fp, "vec2: requires FP");
        assert(c != 0); x /= c; y /= c; return *this;
    }

    friend constexpr vec2 operator+(vec2 a, vec2 b) { return a += b; }
    friend constexpr vec2 operator-(vec2 a, vec2 b) { return a -= b; }
    friend constexpr vec2 operator*(vec2 a, T c) { return a *= c; }
    friend constexpr vec2 operator*(T c, vec2 a) { return a *= c; }
    friend constexpr vec2 operator/(vec2 a, T c) { return a /= c; }

    // Exact for integers, within geo_eps for FP.
    friend constexpr bool operator==(vec2 a, vec2 b) {
        return cmp<P>(a.x, b.x) == 0 && cmp<P>(a.y, b.y) == 0;
    }
    friend constexpr bool operator!=(vec2 a, vec2 b) { return !(a == b); }
    // Lexicographic by (x, y), consistent with operator==.
    friend constexpr bool operator<(vec2 a, vec2 b) {
        if (int s = cmp<P>(a.x, b.x)) return s < 0;
        return cmp<P>(a.y, b.y) < 0;
    }

    constexpr P dot(vec2 o) const { return P(x) * o.x + P(y) * o.y; }
    constexpr P cross(vec2 o) const { return P(x) * o.y - P(y) * o.x; }
    constexpr P l2norm_squared() const { return dot(*this); }
    double l2norm() const { return std::sqrt(double(l2norm_squared())); }
    constexpr vec2 perp() const { return vec2(-y, x); }  // rotated 90 degrees CCW
    double angle() const { return std::atan2(double(y), double(x)); }  // in (-pi, pi]

    void normalize() { *this /= l2norm(); }
    vec2 unit() const { return *this / l2norm(); }

    // Projection of *this onto the direction of o.
    constexpr vec2 project(vec2 o) const {
        static_assert(is_fp, "vec2: requires FP");
        return o * (dot(o) / o.l2norm_squared());
    }
    // Rotated CCW by theta radians.
    vec2 rotate(double theta) const {
        static_assert(is_fp, "vec2: requires FP");
        T c = std::cos(theta), s = std::sin(theta);
        return vec2(x * c - y * s, x * s + y * c);
    }

    friend std::istream& operator>>(std::istream& is, vec2& v) { return is >> v.x >> v.y; }
    friend std::ostream& operator<<(std::ostream& os, vec2 v) { return os << v.x << ' ' << v.y; }
};

// Relative angle from a to b: 1 if (0, pi), -1 if (-pi, 0), 0 if collinear.
template <class T>
constexpr int ccw(vec2<T> a, vec2<T> b) {
    return sgn(a.cross(b));
}

// Orientation of a -> b -> c: 1 if CCW, -1 if CW, 0 if collinear.
template <class T>
constexpr int ccw(vec2<T> a, vec2<T> b, vec2<T> c) {
    return sgn((b - a).cross(c - a));
}

template <class T>
constexpr double l2dist(vec2<T> a, vec2<T> b) {
    return (b - a).l2norm();
}

template <class T>
constexpr typename vec2<T>::P l2dist_squared(vec2<T> a, vec2<T> b) {
    return (b - a).l2norm_squared();
}

// Checks whether two closed line segments ab and cd intersect.
// If `open`, touching at single point (T-junction or shared endpoint) does not count.
template <class T>
bool intersects(vec2<T> a, vec2<T> b, vec2<T> c, vec2<T> d, bool open = false) {
    int abc = ccw(a, b, c), abd = ccw(a, b, d);
    int cda = ccw(c, d, a), cdb = ccw(c, d, b);
    if (!abc && !abd && !cda && !cdb) {  // all collinear or degenerate
        if (b < a) std::swap(a, b);
        if (d < c) std::swap(c, d);
        auto lo = std::max(a, c), hi = std::min(b, d);
        return open ? lo < hi : !(hi < lo);
    }
    int ab = abc * abd, cd = cda * cdb;
    return open ? ab < 0 && cd < 0 : ab <= 0 && cd <= 0;
}

// Finds a pair of segments (ab, cd) in `s` for which `bad(a, b, c, d) == true`
// and returns their indices, or `{-1, -1}` if none.
// `bad` must be symmetric and return true for every pair
// that properly crosses or overlaps collinearly with positive length.
// It may allow touching as long as it is consistent for pairs that share an endpoint.
// (e.g. always true for closed segments, always false for polygon edges).
//
// Degenerate (point) segments are allowed.
//
// O(n log n) Shamos-Hoey; exact for integral T.
template <class T, class Pred>
std::pair<int, int> intersects(const std::vector<std::pair<vec2<T>, vec2<T>>>& s, Pred bad) {
    // The sweep advances in (x, y) lexicographic order;
    // a vertical segment behaves like one with slope of +inf
    // and a point like a zero-length vertical.
    struct segment {
        vec2<T> l, r;  // l <= r
        int id;

        vec2<T> dir() const { return l == r ? vec2<T>(0, 1) : r - l; }
        // Which side of this segment's line `o` lies on, just after the later left endpoint.
        int side(const segment& o) const {
            vec2<T> d = dir();
            int s = ccw(d, o.l - l);
            return s ? s : ccw(d, o.l == o.r ? o.dir() : o.r - l);
        }
        // Order along the sweep line, measured against whichever segment started first.
        // Ties (collinear) are broken by id.
        bool operator<(const segment& o) const {
            int s = o.l < l ? -o.side(*this) : side(o);
            return s ? s > 0 : id < o.id;
        }
    };

    int n = s.size();
    std::vector<segment> seg(n);
    for (int i = 0; i < n; ++i) {
        auto& [l, r, id] = seg[i];
        l = s[i].first, r = s[i].second;
        if (r < l) std::swap(l, r);
        id = i;
    }

    // At the same point, deletes first, then inserts, then point segment deletes.
    // Deleting first prevents T-junctions from distorting the order.
    enum { DEL = 0, INS = 1, DEL_POINT = 2 };
    using ii = std::pair<int, int>;
    std::vector<ii> evt;
    for (int i = 0; i < n; ++i) {
        evt.emplace_back(i, INS);
        evt.emplace_back(i, seg[i].l == seg[i].r ? DEL_POINT : DEL);
    }
    std::sort(evt.begin(), evt.end(), [&](const ii& a, const ii& b) {
        const auto& [ia, type_a] = a;
        const auto& [ib, type_b] = b;
        const vec2<T>& pa = (type_a == INS ? seg[ia].l : seg[ia].r);
        const vec2<T>& pb = (type_b == INS ? seg[ib].l : seg[ib].r);
        if (pa != pb) return pa < pb;
        return type_a < type_b;
    });

    std::set<segment> bbst;
    std::vector<typename std::set<segment>::iterator> iters(n);

    auto check = [&](const segment& a, const segment& b) {
        return bad(a.l, a.r, b.l, b.r);
    };

    int ended = -1;  // last non-point segment deleted
    for (auto [i, type] : evt) {
        if (type == INS) {
            if (ended != -1 && seg[ended].r == seg[i].l && check(seg[ended], seg[i])) {
                return {ended, i};
            }
            auto p = bbst.lower_bound(seg[i]);
            if (p != bbst.end() && check(*p, seg[i])) {
                return {p->id, i};
            }
            if (p != bbst.begin() && check(*std::prev(p), seg[i])) {
                return {std::prev(p)->id, i};
            }
            iters[i] = bbst.insert(p, seg[i]);
        }
        else {
            if (type == DEL) ended = i;
            auto p = iters[i];
            if (std::next(p) != bbst.end() && p != bbst.begin() && check(*std::next(p), *std::prev(p))) {
                return {std::next(p)->id, std::prev(p)->id};
            }
            bbst.erase(p);
        }
    }
    return {-1, -1};
}

// Finds a pair of intersecting closed segments in `s` and returns their indices, or `{-1, -1}` if none.
template <class T>
std::pair<int, int> intersects(const std::vector<std::pair<vec2<T>, vec2<T>>>& s) {
    return intersects(s, [](vec2<T> a, vec2<T> b, vec2<T> c, vec2<T> d) {
        return intersects(a, b, c, d);
    });
}

// Sorts points by argument (-pi, pi], and then by l2 magnitude.
// Arguments are the same as atan2, except (x<0, y=0) maps to pi
// and the origin (0, 0) maps to 0.
template <class T>
void sort_by_argument(std::vector<vec2<T>>& points) {
    // treat origin as +x
    auto dir = [](vec2<T> a) { return a == vec2<T>() ? vec2<T>(1, 0) : a; };

    // argument in (-pi, 0] ?
    auto le_zero = [](vec2<T> a) {
        int sy = sgn(a.y);
        return sy < 0 || (sy == 0 && sgn(a.x) > 0);
    };

    std::sort(points.begin(), points.end(), [&](vec2<T> a, vec2<T> b) {
        vec2<T> da = dir(a), db = dir(b);
        bool la = le_zero(da), lb = le_zero(db);
        if (la != lb) return la;
        if (int s = sgn(da.cross(db))) return s > 0;
        return cmp(a.l2norm_squared(), b.l2norm_squared()) < 0;
    });
}

// Duplicate points are harmless and ignored.
template <class T>
std::vector<vec2<T>> convex_hull(std::vector<vec2<T>> points) {
    if (points.empty()) return {};

    std::swap(points[0], *min_element(points.begin(), points.end()));
    std::sort(points.begin() + 1, points.end(), [o = points[0]](vec2<T> a, vec2<T> b) {
        int s = ccw(o, a, b);
        return s ? s > 0 : cmp(l2dist_squared(o, a), l2dist_squared(o, b)) < 0;
    });

    std::vector<vec2<T>> hull;
    size_t sz = 0;
    for (auto p : points) {
        if (sz && p == hull[sz - 1]) continue;
        while (sz > 1 && ccw(hull[sz - 2], hull[sz - 1], p) <= 0) {
            hull.pop_back(); --sz;
        }
        hull.push_back(p); ++sz;
    }
    return hull;
}

// `hull` is a convex polygon with no duplicate points.
// If `proper`, `a` being on the boundary yields `false`.
template <class T>
bool inside_convex(const std::vector<vec2<T>>& hull, vec2<T> a, bool proper = false) {
    size_t n = hull.size();
    for (size_t i = 0; i < n; ++i) {
        if (ccw(hull[i], hull[(i+1)%n], a) < (proper ? 1 : 0)) return false;
    }
    return true;
}

// Checks whether closed segment `ab` intersects with proper interior of `hull`.
// `hull` is a convex polygon with no duplicate points.
template <class T>
bool intersects(const std::vector<vec2<T>>& hull, vec2<T> a, vec2<T> b) {
    size_t n = hull.size();
    for (size_t i = 0; i < n; ++i) {
        if (ccw(hull[i], hull[(i+1)%n], a) <= 0 &&
            ccw(hull[i], hull[(i+1)%n], b) <= 0) return false;
    }
    if (std::all_of(hull.begin(), hull.end(),
        [&](vec2<T> h) { return ccw(a, b, h) >= 0; })) return false;
    if (std::all_of(hull.begin(), hull.end(),
        [&](vec2<T> h) { return ccw(a, b, h) <= 0; })) return false;
    return true;
}

// If there are duplicate points, the returned pair will have distance of zero.
template <class T>
std::pair<vec2<T>, vec2<T>> closest_pair(std::vector<vec2<T>> points) {
    using P = typename vec2<T>::P;
    assert(points.size() >= 2);

    auto ceil_sqrt = [](P d2) -> P {
        P r = std::ceil(std::sqrt((double)d2));
        if constexpr (!vec2<T>::is_fp) {
            while (r * r < d2) ++r;
            while (r > 0 && (r - 1) * (r - 1) >= d2) --r;
        }
        return r;
    };

    auto clampT = [](P v) {
        return (T)std::clamp<P>(v, std::numeric_limits<T>::lowest(), std::numeric_limits<T>::max());
    };

    std::sort(points.begin(), points.end(), [](vec2<T> a, vec2<T> b) {
        if (int s = cmp<P>(a.y, b.y)) return s < 0;
        return cmp<P>(a.x, b.x) < 0;
    });

    auto md2 = l2dist_squared(points[0], points[1]);
    auto md = ceil_sqrt(md2);
    std::pair<vec2<T>, vec2<T>> res(points[0], points[1]);

    std::set<vec2<T>> bst;
    auto it = points.begin();

    for (auto p : points) {
        while (it < points.end() && it->y + md <= p.y) bst.erase(*(it++));

        auto lb = bst.lower_bound(vec2<T>(clampT(p.x - md), p.y));
        auto ub = bst.upper_bound(vec2<T>(clampT(p.x + md), p.y));

        for (auto q = lb; q != ub; ++q) {
            auto d2 = l2dist_squared(p, *q);
            if (cmp(md2, d2) > 0) {
                md2 = d2;
                md = ceil_sqrt(d2);
                res = {p, *q};
            }
        }

        bst.emplace(p);
    }

    return res;
}

template <class T>
std::pair<vec2<T>, vec2<T>> furthest_pair(const std::vector<vec2<T>>& points) {
    assert(points.size() >= 2);
    auto hull = convex_hull(points);
    int n = hull.size();
    if (n == 1) return {hull[0], hull[0]};

    auto md = l2dist_squared(hull[0], hull[1]);
    std::pair<vec2<T>, vec2<T>> res(hull[0], hull[1]);

    auto update = [&](int i, int j) {
        auto d = l2dist_squared(hull[i], hull[j]);
        if (cmp(md, d) < 0) {
            md = d;
            res = {hull[i], hull[j]};
        }
    };

    auto edge = [&](int i) { return hull[(i+1)%n] - hull[i]; };

    for (int i = 0, j = 1; i < n; ++i) {
        while (sgn(edge(i).cross(edge(j))) > 0) j = (j+1)%n;
        update(i, j);
        update((i+1)%n, j);
    }

    return res;
}

std::pair<vec2<double>, double> circumcircle(vec2<double> a, vec2<double> b, vec2<double> c) {
    b -= a; c -= a;
    double d = 2. * b.cross(c);
    assert(sgn(d) != 0);
    double ux = (c.y * b.l2norm_squared() - b.y * c.l2norm_squared()) / d;
    double uy = (b.x * c.l2norm_squared() - c.x * b.l2norm_squared()) / d;
    vec2<double> u(ux, uy);
    return {u + a, u.l2norm()};
}

namespace geometry_detail {
std::pair<vec2<double>, double> mec_recurse(std::vector<vec2<double>>& p, std::vector<vec2<double>>& s) {
    if (p.size() == 0) {
        if (s.size() == 0) return {vec2(0., 0.), -1.};
        if (s.size() == 1) return {s[0], 0.};
        if (s.size() == 2) return {(s[0] + s[1]) / 2, (s[0] - s[1]).l2norm() / 2};
    }
    if (s.size() == 3) return circumcircle(s[0], s[1], s[2]);

    vec2<double> c;
    double r;

    auto u = p.back(); p.pop_back();
    std::tie(c, r) = mec_recurse(p, s);
    if (cmp((u - c).l2norm(), r) <= 0) {
        p.push_back(u);
        return {c, r};
    }

    s.push_back(u);
    std::tie(c, r) = mec_recurse(p, s);
    s.pop_back();
    p.push_back(u);
    return {c, r};
}
} // namespace geometry_detail

// Welzl's expected O(n).
// Not tested for `points` with duplicates.
std::pair<vec2<double>, double> minimum_enclosing_circle(std::vector<vec2<double>> points) {
    std::shuffle(points.begin(), points.end(), std::default_random_engine());
    std::vector<vec2<double>> support;
    return geometry_detail::mec_recurse(points, support);
}
