#pragma once
#include<algorithm>
#include<cassert>
#include<cmath>
#include<deque>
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

namespace geometry_detail {
// Exact sign of v, no tolerance even for FP.
template <class S>
constexpr int exact_sgn(S v) { return (v > 0) - (v < 0); }
} // namespace geometry_detail

// Coordinates for vec2<int> should satisfy |x|, |y| <= ~1e9
// so that differences fit in int and products (dot, cross, l2norm_squared) fit in long long.
template <class T>
struct vec2 {
    // Scalar type of products: long long for integers, at least double for FP.
    using P = std::conditional_t<std::is_integral_v<T>, long long,
              std::conditional_t<std::is_same_v<T, float>, double, T>>;
    static constexpr bool is_fp = std::is_floating_point_v<T>;

    T x = 0, y = 0;

    constexpr vec2() = default;
    constexpr vec2(T x, T y) : x(x), y(y) {}

    constexpr vec2 operator-() const { return vec2(-x, -y); }

    constexpr vec2& operator+=(vec2 o) { x += o.x; y += o.y; return *this; }
    constexpr vec2& operator-=(vec2 o) { x -= o.x; y -= o.y; return *this; }
    constexpr vec2& operator*=(T c) { x *= c; y *= c; return *this; }
    constexpr vec2& operator/=(T c) {
        static_assert(is_fp);   // requires FP
        assert(c != 0); x /= c; y /= c; return *this;
    }

    friend constexpr vec2 operator+(vec2 a, vec2 b) { return a += b; }
    friend constexpr vec2 operator-(vec2 a, vec2 b) { return a -= b; }
    friend constexpr vec2 operator*(vec2 a, T c) { return a *= c; }
    friend constexpr vec2 operator*(T c, vec2 a) { return a *= c; }
    friend constexpr vec2 operator/(vec2 a, T c) { return a /= c; }

    // Exact even for FP; use approx_eq for tolerance.
    friend constexpr bool operator==(vec2 a, vec2 b) { return a.x == b.x && a.y == b.y; }
    friend constexpr bool operator!=(vec2 a, vec2 b) { return !(a == b); }
    // Lexicographic by (x, y), exact; a strict weak ordering usable in sort / std::set.
    friend constexpr bool operator<(vec2 a, vec2 b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    }

    constexpr P dot(vec2 o) const { return P(x) * o.x + P(y) * o.y; }
    constexpr P cross(vec2 o) const { return P(x) * o.y - P(y) * o.x; }
    constexpr P l2norm_squared() const { return dot(*this); }
    double l2norm() const { return std::hypot(double(x), double(y)); }  // no overflow/underflow
    constexpr vec2 perp() const { return vec2(-y, x); }  // rotated 90 degrees CCW
    // In (-pi, pi]; y = -0.0 is treated as +0.0 so that (x<0, y=0) maps to pi.
    double angle() const { return std::atan2(y == 0 ? 0. : double(y), double(x)); }

    void normalize() { *this /= l2norm(); }
    vec2 unit() const { return *this / l2norm(); }

    // Projection of *this onto the direction of o.
    constexpr vec2 project(vec2 o) const {
        static_assert(is_fp);   // requires FP
        return o * (dot(o) / o.l2norm_squared());
    }
    // Rotated CCW by theta radians.
    vec2 rotate(double theta) const {
        static_assert(is_fp);   // requires FP
        T c = std::cos(theta), s = std::sin(theta);
        return vec2(x * c - y * s, x * s + y * c);
    }

    friend std::istream& operator>>(std::istream& is, vec2& v) { return is >> v.x >> v.y; }
    friend std::ostream& operator<<(std::ostream& os, vec2 v) { return os << v.x << ' ' << v.y; }
};

// Coordinate-wise equality within geo_eps for FP; exact for integers.
template <class T>
constexpr bool approx_eq(vec2<T> a, vec2<T> b) {
    using P = typename vec2<T>::P;
    return cmp<P>(a.x, b.x) == 0 && cmp<P>(a.y, b.y) == 0;
}

// (b - a) x (c - a), exact (as computed): twice the signed area of triangle abc.
template <class T>
constexpr typename vec2<T>::P cross(vec2<T> a, vec2<T> b, vec2<T> c) {
    return (b - a).cross(c - a);
}

// Relative angle from a to b: 1 if (0, pi), -1 if (-pi, 0), 0 if collinear.
// Exact for integers. Scale-free for FP: collinear if the sine of the angle is within geo_eps
// (a zero vector is collinear with anything).
template <class T>
int ccw(vec2<T> a, vec2<T> b) {
    if constexpr (!vec2<T>::is_fp) return geometry_detail::exact_sgn(a.cross(b));
    else {
        double l = a.l2norm() * b.l2norm();
        return l == 0 ? 0 : sgn(a.cross(b) / l);
    }
}

// Orientation of a -> b -> c: 1 if CCW, -1 if CW, 0 if collinear.
// Exact for integers; use `ccw_exact` for FP without tolerance.
// For FP, geo_eps is a distance: collinear if the smallest height of triangle abc
// (the one onto its longest side) is within geo_eps, regardless of side lengths.
// Invariant under permuting a, b, c (up to sign).
template <class T>
int ccw(vec2<T> a, vec2<T> b, vec2<T> c) {
    if constexpr (!vec2<T>::is_fp) return geometry_detail::exact_sgn(cross(a, b, c));
    else {
        double l = std::max({(b - a).l2norm(), (c - a).l2norm(), (c - b).l2norm()});
        return l == 0 ? 0 : sgn(cross(a, b, c) / l);
    }
}

// Same as above, without tolerance even for FP (orientation as computed).
template <class T>
constexpr int ccw_exact(vec2<T> a, vec2<T> b, vec2<T> c) {
    return geometry_detail::exact_sgn(cross(a, b, c));
}

template <class T>
constexpr double l2dist(vec2<T> a, vec2<T> b) {
    return (b - a).l2norm();
}

template <class T>
constexpr typename vec2<T>::P l2dist_squared(vec2<T> a, vec2<T> b) {
    return (b - a).l2norm_squared();
}

// Computes twice the signed area of a simple polygon `p` (positive if CCW).
template <class T>
typename vec2<T>::P polygon_area(const std::vector<vec2<T>>& p) {
    typename vec2<T>::P a(0);
    int n = p.size();
    for (int i = 0; i < n; ++i) a += p[i].cross(p[(i+1)%n]);
    return a;
}

namespace geometry_detail {
template <bool exact, class T>
bool segments_intersect(vec2<T> a, vec2<T> b, vec2<T> c, vec2<T> d, bool open) {
    auto orient = [](vec2<T> p, vec2<T> q, vec2<T> r) {
        if constexpr (exact) return ccw_exact(p, q, r);
        else return ccw(p, q, r);
    };
    int abc = orient(a, b, c), abd = orient(a, b, d);
    int cda = orient(c, d, a), cdb = orient(c, d, b);
    if (!abc && !abd && !cda && !cdb) {  // all collinear or degenerate
        // compare along the longer segment's direction
        auto u = (b - a).l2norm_squared() >= (d - c).l2norm_squared() ? b - a : d - c;
        if (u == vec2<T>()) {  // both ab, cd are points
            if (open) return false;
            if constexpr (exact) return a == c;
            else return approx_eq(a, c);
        }
        auto s = [&](vec2<T> p) { return u.dot(p - a); };
        auto lo = std::max(std::min(s(a), s(b)), std::min(s(c), s(d)));
        auto hi = std::min(std::max(s(a), s(b)), std::max(s(c), s(d)));
        if constexpr (exact || !vec2<T>::is_fp) return open ? lo < hi : lo <= hi;
        else {
            // overlap length, as a distance along u
            int o = sgn((hi - lo) / u.l2norm());
            return open ? o > 0 : o >= 0;
        }
    }
    int ab = abc * abd, cd = cda * cdb;
    return open ? ab < 0 && cd < 0 : ab <= 0 && cd <= 0;
}
} // namespace geometry_detail

// Checks whether two closed line segments ab and cd intersect.
// If `open`, touching at single point (T-junction or shared endpoint) does not count.
// Exact for integers; tolerant for FP, with geo_eps as a distance (see ccw).
template <class T>
bool intersects(vec2<T> a, vec2<T> b, vec2<T> c, vec2<T> d, bool open = false) {
    return geometry_detail::segments_intersect<false>(a, b, c, d, open);
}

// Same as above, without tolerance even for FP (orientation as computed).
template <class T>
bool intersects_exact(vec2<T> a, vec2<T> b, vec2<T> c, vec2<T> d, bool open = false) {
    return geometry_detail::segments_intersect<true>(a, b, c, d, open);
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
        // Exact even for FP, since it orders the std::set.
        int side(const segment& o) const {
            using geometry_detail::exact_sgn;
            vec2<T> d = dir();
            int s = exact_sgn(d.cross(o.l - l));
            return s ? s : exact_sgn(d.cross(o.l == o.r ? o.dir() : o.r - l));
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
// Uses the exact predicate, so it agrees with the sweep's own (exact) ordering even for FP;
// a tolerant predicate could reject a tiny proper crossing and break the sweep's contract.
template <class T>
std::pair<int, int> intersects(const std::vector<std::pair<vec2<T>, vec2<T>>>& s) {
    return intersects(s, [](vec2<T> a, vec2<T> b, vec2<T> c, vec2<T> d) {
        return intersects_exact(a, b, c, d);
    });
}

// Exact three-way comparison of the arguments of nonzero `a` and `b`, ordered over (-pi, pi].
// No geo_eps tolerance, so it is a strict weak ordering for exactly representable products
// (integers, or FP whose cross products round exactly).
// For general FP, the cross product is as computed,
// and nearly collinear directions may order inconsistently in rare cases.
template <class T>
int arg_cmp(vec2<T> a, vec2<T> b) {
    // argument in (-pi, 0] ?
    auto le_zero = [](vec2<T> v) { return v.y < 0 || (v.y == 0 && v.x > 0); };
    bool la = le_zero(a), lb = le_zero(b);
    if (la != lb) return la ? -1 : 1;
    return -geometry_detail::exact_sgn(a.cross(b));
}

// Sorts points by argument (-pi, pi], and then by l2 magnitude.
// Arguments are the same as atan2, except (x<0, y=0) maps to pi
// and the origin (0, 0) maps to 0.
// Comparisons are exact even for FP (no geo_eps).
template <class T>
void sort_by_argument(std::vector<vec2<T>>& points) {
    // treat origin as +x
    auto dir = [](vec2<T> a) { return a == vec2<T>() ? vec2<T>(1, 0) : a; };

    std::sort(points.begin(), points.end(), [&](vec2<T> a, vec2<T> b) {
        if (int s = arg_cmp(dir(a), dir(b))) return s < 0;
        return a.l2norm_squared() < b.l2norm_squared();
    });
}

// Returns the strict convex hull (no collinear points) in CCW order, starting from the lexicographically smallest point.
// Duplicate points are harmless and ignored.
// No geo_eps tolerance. For FP, orientation is as computed (not exact predicates):
// nearly collinear points may survive as hull vertices, and for (nearly) collinear inputs the turn at hull[0] may compute to 0.
// Uses Andrew's monotone chain: the sort is lexicographic, which stays a strict weak ordering under FP rounding
// (an angular sort around a pivot does not for near-collinear points).
template <class T>
std::vector<vec2<T>> convex_hull(std::vector<vec2<T>> points) {
    std::sort(points.begin(), points.end());
    points.erase(std::unique(points.begin(), points.end()), points.end());
    size_t n = points.size();
    if (n <= 1) return points;

    std::vector<vec2<T>> hull;
    auto add = [&](vec2<T> p, size_t floor) {
        while (hull.size() > floor && cross(hull[hull.size() - 2], hull.back(), p) <= 0) hull.pop_back();
        hull.push_back(p);
    };
    for (size_t i = 0; i < n; ++i) add(points[i], 1);                  // lower chain
    for (size_t i = n - 1, lower = hull.size(); i-- > 0; ) add(points[i], lower);  // upper chain
    hull.pop_back();  // == points[0]
    return hull;
}

// Checks whether `p` lies on closed[open] segment `ab`.
template <class T>
bool on_segment(vec2<T> p, vec2<T> a, vec2<T> b, bool open = false) {
    if (ccw_exact(a, b, p) != 0) return false;
    if ((a - p).dot(b - p) < 0) return true;
    return !open && (p == a || p == b);
}

// Returns +1 if `a` lies strictly inside `P`, 0 if on its boundary, or -1 if strictly outside.
// `P` is a strictly convex polygon in CCW order with no duplicate or collinear vertices.
// Fewer than 3 vertices are treated as a point or segment.
// Exact for integers; no geo_eps tolerance for FP: orientation is as computed.
// O(log n).
template <class T>
int inside_convex(const std::vector<vec2<T>>& P, vec2<T> a) {
    int n = P.size();
    if (n < 3) return n && intersects_exact(P[0], P[n-1], a, a) ? 0 : -1;
    int l = ccw_exact(P[0], P[1], a), r = ccw_exact(P[0], P[n-1], a);
    if (l < 0 || r > 0) return -1;  // outside the wedge at P[0]
    int lo = 1, hi = n-1;           // ccw_exact(P[0], P[lo], a) >= 0 > ccw_exact(P[0], P[hi], a)
    while (lo+1 < hi) {
        int mid = (lo + hi)/2;
        (ccw_exact(P[0], P[mid], a) >= 0 ? lo : hi) = mid;
    }
    int s = ccw_exact(P[lo], P[lo+1], a);
    if (s < 0) return -1;
    if (s == 0) return 0;
    if ((lo == 1 && l == 0) || (lo == n-2 && r == 0)) return 0;  // on edge P[0]P[1] or P[n-1]P[0]
    return +1;
}

// Returns +1 if `a` lies strictly inside `P`, 0 if on its boundary, or -1 if strictly outside.
// `P` is a simple polygon with no duplicate vertices.
// Fewer than 3 vertices are treated as a point or segment.
// Exact for integers; no geo_eps tolerance for FP: orientation is as computed.
// O(n).
template <class T>
int inside_nonconvex(const std::vector<vec2<T>>& P, vec2<T> a) {
    int n = P.size();
    bool in = false;
    for (int i = 0; i < n; ++i) {
        vec2<T> p = P[i], q = P[(i+1)%n];
        if (on_segment(a, p, q)) return 0;
        // Half-open in y, so that a vertex on the ray is counted consistently and horizontal edges never.
        bool up = q.y > a.y;
        if ((p.y > a.y) != up && ccw_exact(a, p, q) == (up ? 1 : -1)) in = !in;
    }
    return in ? +1 : -1;
}

// Checks whether closed segment `ab` is entirely within `P`, including its boundary.
// `P` is a simple polygon in CCW order with no duplicate or collinear vertices.
// Fewer than 3 vertices are treated as a point or segment.
// Exact for integers; no geo_eps tolerance for FP: orientation is as computed,
// do not rely on cases where `ab` touches the boundary under FP.
// O(n).
template <class T>
bool inside_nonconvex(const std::vector<vec2<T>>& P, vec2<T> a, vec2<T> b) {
    int n = P.size();
    if (inside_nonconvex(P, a) < 0) return false;
    if (n < 3) return inside_nonconvex(P, b) >= 0;

    for (int i = 0; i < n; ++i) {
        vec2<T> p = P[i], q = P[(i+1)%n], r = P[(i+2)%n];
        int pqa = ccw_exact(p, q, a), pqb = ccw_exact(p, q, b);
        // ab meets pq strictly between p and q
        if (ccw_exact(a, b, p) * ccw_exact(a, b, q) < 0 && pqa * pqb <= 0 && (pqa < 0 || pqb < 0)) return false;
        // ab passes through or ends at q:
        // both qa and qb must lie in the closed interior angle at q
        if (on_segment(q, a, b)) {
            int qra = ccw_exact(q, r, a), qrb = ccw_exact(q, r, b);
            auto in_angle = [&](int s, int t) {
                return ccw_exact(p, q, r) >= 0 ? s >= 0 && t >= 0 : s >= 0 || t >= 0;
            };
            if (!in_angle(pqa, qra) || !in_angle(pqb, qrb)) return false;  // trivially true for a == q or b == q
        }
    }
    return true;
}

// Checks whether closed segment `ab` intersects with proper interior of `P`.
// `P` is a convex polygon in CCW order with no duplicate vertices.
template <class T>
bool intersects(const std::vector<vec2<T>>& P, vec2<T> a, vec2<T> b) {
    size_t n = P.size();
    for (size_t i = 0; i < n; ++i) {
        if (ccw(P[i], P[(i+1)%n], a) <= 0 &&
            ccw(P[i], P[(i+1)%n], b) <= 0) return false;
    }
    if (std::all_of(P.begin(), P.end(),
        [&](vec2<T> p) { return ccw(a, b, p) >= 0; })) return false;
    if (std::all_of(P.begin(), P.end(),
        [&](vec2<T> p) { return ccw(a, b, p) <= 0; })) return false;
    return true;
}

// Returns the indices of two tangent vertices from `a` onto `P`.
// `P` is a convex polygon in CCW order with no duplicate or collinear vertices,
// and `a` is strictly outside `P`.
// If a tangent line contains an edge, the vertex closest to `a` is selected.
// O(log n).
template <class T>
std::pair<int, int> convex_tangent_vertices(const std::vector<vec2<T>>& P, vec2<T> a) {
    int n = P.size();
    assert(n > 2);
    auto D = [&](int i) { return ccw(a, P[i], P[(i+1)%n]); };
    auto S = [&](int i) { return ccw(a, P[0], P[i]); };
    auto search = [](int lo, int hi, auto pred) {   // pred: true->false on (lo, hi)
        while (lo+1 < hi) {
            int mid = (lo + hi)/2;
            (pred(mid) ? lo : hi) = mid;
        }
        return hi;
    };
    // Vertex in [l, r) where s*D turns from positive to negative.
    // No collinear vertices, so a zero run of D has length at most 1.
    auto tangent = [&](int l, int r, int s) {
        int u = search(l-1, r-1, [&](int i) { return s*D(i) > 0; });
        if (D(u) != 0) return u;
        return (a - P[u]).dot(P[u+1] - P[u]) < 0 ? u : u+1;
    };

    int s1 = S(1), s2 = S(n-1);
    if (s1 && s1 == -s2) {  // P[0] is in the back (s1 > 0) or front (s1 < 0)
        int m = search(1, n-1, [&](int i) { return s1*S(i) > 0; });
        return {tangent(0, m, s1), tangent(m-1, n, -s1)};
    }
    int s = s1 ? s1 : s2;   // P[0] is a tangent point
    int t = !s1 ? (s < 0) : !s2 ? (s > 0 ? n-1 : 0) : 0;   // tie-break on a tangent edge at P[0]
    return {t, tangent(!s1, n - !s2, s)};
}

// If there are duplicate points, the returned pair will have distance of zero.
template <class T>
std::pair<vec2<T>, vec2<T>> closest_pair(std::vector<vec2<T>> points) {
    using P = typename vec2<T>::P;
    assert(points.size() >= 2);

    // Window half-width md >= sqrt(md2): exact ceiling for integers.
    // For FP, sqrt is inflated slightly to cover rounding in the computed distances.
    // With md >= that bound, the window tests below are safe since FP rounding is monotone.
    auto ceil_sqrt = [](P d2) -> P {
        if constexpr (vec2<T>::is_fp) {
            return std::sqrt(d2) * (1 + 1e-12);
        }
        else {
            P r = std::ceil(std::sqrt((double)d2));
            while (r * r < d2) ++r;
            while (r > 0 && (r - 1) * (r - 1) >= d2) --r;
            return r;
        }
    };

    auto clampT = [](P v) {
        return (T)std::clamp<P>(v, std::numeric_limits<T>::lowest(), std::numeric_limits<T>::max());
    };

    // by (y, x), exact
    std::sort(points.begin(), points.end(), [](vec2<T> a, vec2<T> b) {
        return a.y < b.y || (a.y == b.y && a.x < b.x);
    });

    auto md2 = l2dist_squared(points[0], points[1]);
    auto md = ceil_sqrt(md2);
    std::pair<vec2<T>, vec2<T>> res(points[0], points[1]);

    std::set<vec2<T>> bst;
    auto it = points.begin();

    for (auto p : points) {
        while (it < points.end() && it->y + md < p.y) bst.erase(*(it++));

        constexpr T lo = std::numeric_limits<T>::lowest(), hi = std::numeric_limits<T>::max();
        auto lb = bst.lower_bound(vec2<T>(clampT(p.x - md), lo));
        auto ub = bst.upper_bound(vec2<T>(clampT(p.x + md), hi));

        for (auto q = lb; q != ub; ++q) {
            auto d2 = l2dist_squared(p, *q);
            if (d2 < md2) {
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
std::pair<vec2<T>, vec2<T>> farthest_pair(const std::vector<vec2<T>>& points) {
    assert(points.size() >= 2);
    auto H = convex_hull(points);
    int n = H.size();
    if (n == 1) return {H[0], H[0]};

    auto md = l2dist_squared(H[0], H[1]);
    std::pair<vec2<T>, vec2<T>> res(H[0], H[1]);

    auto update = [&](int i, int j) {
        auto d = l2dist_squared(H[i], H[j]);
        if (md < d) {
            md = d;
            res = {H[i], H[j]};
        }
    };

    auto f = [&](int i, int k) { return cross(H[i], H[(i+1)%n], H[k]); };

    for (int i = 0, j = 1; i < n; ++i) {
        while (f(i, (j+1)%n) > f(i, j)) j = (j+1)%n;
        update(i, j);
        update((i+1)%n, j);
    }

    return res;
}

namespace geometry_detail {
// Wide scalar for half-plane predicates: __int128 for integers, the product type for FP.
template <class T>
using hp_wide_t = std::conditional_t<std::is_integral_v<T>, __int128, typename vec2<T>::P>;
} // namespace geometry_detail

// Closed half-plane a x + b y + c >= 0 with (a, b) != (0, 0).
// (a, b) is the inward normal; the boundary is directed along (b, -a), interior on the left.
// T is double, or an integer type for exact predicates in `halfplane_intersection`.
// For integers, coefficients are long long and the predicates are exact if
// |a|, |b| <= A and |c| <= C with A^2 C <= ~2.5e37,
// e.g. all coefficients up to ~2.9e12, or the two-point constructor with |x|, |y| <= ~1e9.
// For FP, absolute accuracy degrades with the distance of the boundary from the origin
// (c carries it); translate the input near the origin if coordinates are large.
template <class T>
struct halfplane {
    using P = typename vec2<T>::P;
    using W = geometry_detail::hp_wide_t<T>;
    P a = 0, b = 0, c = 0;

    halfplane() = default;
    // a x + b y + c >= 0.
    constexpr halfplane(P a, P b, P c) : a(a), b(b), c(c) { assert(a != 0 || b != 0); }
    // Points on or to the left of the directed line passing p in direction d.
    // For FP the boundary passes through p up to rounding.
    constexpr halfplane(vec2<T> p, vec2<T> d)
        : a(-d.y), b(d.x), c(-(a*p.x + b*p.y)) { assert(a != 0 || b != 0); }

    constexpr vec2<P> normal() const { return vec2<P>(a, b); }  // inward
    constexpr vec2<P> dir() const { return vec2<P>(b, -a); }    // boundary direction

    // a q.x + b q.y + c, in the wide type (exact for integers).
    constexpr W eval(vec2<T> q) const { return W(a)*q.x + W(b)*q.y + c; }
    // Whether `q` lies strictly outside.
    // No geo_eps tolerance (sign as computed),
    // so a slightly empty intersection is not mistaken for a nonempty one.
    bool out(vec2<T> q) const { return geometry_detail::exact_sgn(eval(q)) < 0; }
};

// Returns the intersection point of the boundary lines of `h` and `g`, which must not be parallel.
// By Cramer's rule; for integers, the exact numerators and denominator are divided in long double.
template <class T>
vec2<double> intersection(const halfplane<T>& h, const halfplane<T>& g) {
    using W = geometry_detail::hp_wide_t<T>;
    W d = W(h.a) * g.b - W(g.a) * h.b;
    W x = W(h.b) * g.c - W(g.b) * h.c;
    W y = W(h.c) * g.a - W(g.c) * h.a;
    using D = std::conditional_t<std::is_integral_v<T>, long double, W>;
    return vec2<double>(double(D(x) / D(d)), double(D(y) / D(d)));
}

namespace geometry_detail {
// Side of the intersection point of the boundary lines of `h` and `g` w.r.t. `e`:
// 1 if strictly inside, 0 if on the line, -1 if strictly outside.
// Exact for integers: sign(det[h; g; e]) * sign(h.a g.b - g.a h.b), in __int128 (|det| <= 6 A^2 C).
// For FP, the sign of `e` at the computed point, as computed.
template <class T>
int vertex_side(const halfplane<T>& h, const halfplane<T>& g, const halfplane<T>& e) {
    if constexpr (vec2<T>::is_fp) {
        vec2<double> v = intersection(h, g);
        return exact_sgn(e.a * v.x + e.b * v.y + e.c);
    }
    else {
        using L = __int128;
        L d = L(h.a) * g.b - L(g.a) * h.b;
        L det = L(h.a) * (L(g.b) * e.c - L(e.b) * g.c)
              - L(h.b) * (L(g.a) * e.c - L(e.a) * g.c)
              + L(h.c) * (L(g.a) * e.b - L(e.a) * g.b);
        return exact_sgn(det) * exact_sgn(d);
    }
}

// For parallel (or antiparallel) `h` and `g`: the side of `g` that the boundary of `h` lies on,
// i.e. the sign of `g` at the foot of the perpendicular from the origin to h's line,
// times |n_h|^2 > 0: g.c |n_h|^2 - h.c (n_h . n_g). Exact for integers (|.| <= 4 A^2 C).
template <class T>
int parallel_side(const halfplane<T>& h, const halfplane<T>& g) {
    using W = hp_wide_t<T>;
    W nn = W(h.a) * h.a + W(h.b) * h.b;
    W ng = W(h.a) * g.a + W(h.b) * g.b;
    return exact_sgn(W(g.c) * nn - W(h.c) * ng);
}
} // namespace geometry_detail

// Computes the intersection of half-planes `hp`, which must be bounded (or empty);
// add a bounding box if necessary.
// Returns the half-planes supporting the intersection in CCW order, or empty if void.
//
// The half-planes are closed by default, and open (boundary excluded) if `open`,
// in which case the result is nonempty iff the intersection has positive area.
//
// For integral T, all predicates are exact, so degenerate cases are decided correctly:
// closed: a segment or point intersection counts as nonempty (then its vertices repeat);
// open: it counts as empty.
// For FP, no geo_eps tolerance: emptiness is decided by sign tests as computed.
// A degenerate (segment or point) intersection counts as nonempty
// if the computed vertices do not fall outside by rounding.
// Do not rely on it under FP, and `open` gives no guarantee either.
// O(n log n).
template <class T>
std::vector<halfplane<T>> halfplane_intersection(std::vector<halfplane<T>> hp, bool open = false) {
    using H = halfplane<T>;
    using W = geometry_detail::hp_wide_t<T>;
    using geometry_detail::exact_sgn;
    // cross and dot of the boundary directions (b, -a); coefficients are used as given
    // (not normalized), so all predicates and `intersection` see the same lines.
    auto dcross = [](const H& h, const H& g) { return exact_sgn(W(h.a) * g.b - W(h.b) * g.a); };
    auto ddot = [](const H& h, const H& g) { return exact_sgn(W(h.a) * g.a + W(h.b) * g.b); };

    // sort by the argument of the direction in (-pi, pi], exact
    auto lower = [](const H& h) { return h.a > 0 || (h.a == 0 && h.b > 0); };  // arg in (-pi, 0]
    std::sort(hp.begin(), hp.end(), [&](const H& h, const H& g) {
        bool x = lower(h), y = lower(g);
        if (x != y) return x;
        return dcross(h, g) > 0;
    });

    auto same_dir = [&](const H& h, const H& g) { return dcross(h, g) == 0 && ddot(h, g) > 0; };
    auto opposite_dir = [&](const H& h, const H& g) { return dcross(h, g) == 0 && ddot(h, g) < 0; };
    // h is strictly more restrictive than g (same direction); exact, either is fine on a tie
    auto tighter = [](const H& h, const H& g) { return geometry_detail::parallel_side(h, g) > 0; };
    // Whether the vertex of lines h, g is to be cut off by e.
    auto cut = [open](const H& h, const H& g, const H& e) {
        return geometry_detail::vertex_side(h, g, e) < (open ? 1 : 0);
    };

    // dedup parallels in place
    size_t m = 0;
    for (size_t i = 0; i < hp.size(); ++i) {
        if (m && same_dir(hp[i], hp[m-1])) {
            if (tighter(hp[i], hp[m-1])) hp[m-1] = hp[i];
        }
        else hp[m++] = hp[i];
    }
    // safety net for the wrap-around; equal directions sort adjacent anyway
    if (m > 1 && same_dir(hp[0], hp[m-1])) {
        if (tighter(hp[m-1], hp[0])) hp[0] = hp[m-1];
        --m;
    }
    hp.resize(m);

    // deque kept in-place as hp[ft, bk)
    size_t ft = 0, bk = 0;
    for (size_t i = 0; i < m; ++i) {
        const H a = hp[i];
        while (bk - ft > 1 && cut(hp[bk-2], hp[bk-1], a)) --bk;
        while (bk - ft > 1 && cut(hp[ft], hp[ft+1], a)) ++ft;
        if (bk > ft && opposite_dir(a, hp[bk-1])) {
            // strip between antiparallel lines; void if its width is negative (or zero, if open)
            int s = geometry_detail::parallel_side(a, hp[bk-1]);
            if (s < (open ? 1 : 0)) return {};
        }
        hp[bk++] = a;   // safe; bk <= i always
    }
    while (bk - ft > 2 && cut(hp[bk-2], hp[bk-1], hp[ft])) --bk;
    while (bk - ft > 2 && cut(hp[ft], hp[ft+1], hp[bk-1])) ++ft;
    if (bk - ft < 3) return {};

    hp.resize(bk);
    hp.erase(hp.begin(), hp.begin() + ft);
    return hp;
}

std::pair<vec2<double>, double> circumcircle(vec2<double> a, vec2<double> b, vec2<double> c) {
    b -= a; c -= a;
    double d = 2. * b.cross(c);
    assert(d != 0); // only guards the division; nearly collinear is allowed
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
    // relative tolerance, so that nearly co-circular points don't join the support set
    // (and yield ill-conditioned circumcircles) at any scale
    constexpr double rel_eps = 1e-9;
    if ((u - c).l2norm() <= r * (1 + rel_eps)) {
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
