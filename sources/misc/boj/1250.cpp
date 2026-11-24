/*
 * 색칠된 공들
 * BOJ 1250
 *
 * segment tree
 * Date: 2026.11.24
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using u32 = uint32_t;
using u64 = uint64_t;

// zero-initialized, 64-byte aligned (one tree node = 16 x u32 = one cache line)
template <class T>
T* alloc64(size_t n) {
    size_t bytes = max<size_t>((n * sizeof(T) + 63) & ~63, 64);
    T* p = static_cast<T*>(aligned_alloc(64, bytes));
    memset(p, 0, bytes);
    return p;
}

constexpr int roundup16(int n) { return (n + 15) & ~15; }

// max tree, branching factor 16
struct max_tree16 {
    int H = 0;
    u32* d[8];

    static u32 max16(const u32* c) {
        u32 m = 0;
        for (int j = 0; j < 16; ++j) m = max(m, c[j]);
        return m;
    }
    static int first_eq16(const u32* c, u32 v) {
        for (int j = 0;; ++j) if (c[j] == v) return j;
    }

    // `leaves` must hold roundup16(n) entries, zero-padded
    max_tree16(u32* leaves, int n) {
        d[H++] = leaves;
        for (int c = n; c > 1; ++H) {
            c = (c + 15) >> 4;
            d[H] = alloc64<u32>(roundup16(c));
            for (int i = 0; i < c; ++i) d[H][i] = max16(d[H-1] + 16*i);
        }
    }

    u32 top() const { return d[H-1][0]; }

    int argmax() const {
        u32 m = top(); // assumed > 0
        int i = 0;
        for (int h = H-2; h >= 0; --h) i = 16*i + first_eq16(d[h] + 16*i, m);
        return i;
    }

    void erase(int i) {
        d[0][i] = 0;
        for (int h = 1; h < H; ++h) {
            i >>= 4;
            u32 v = max16(d[h-1] + 16*i);
            if (d[h][i] == v) break;
            d[h][i] = v;
        }
    }

    void add(int i, u32 w) {
        u32 v = (d[0][i] += w);
        for (int h = 1; h < H; ++h) {
            i >>= 4;
            if (d[h][i] >= v) break;
            d[h][i] = v;
        }
    }
};

// set of [0, n) as a 64-ary bitset tree, initially full
struct fast_set {
    int n, lg = 0;
    u64* seg[6];
    int words[6];

    explicit fast_set(int n) : n(n) {
        int cnt = n;
        do {
            int w = (cnt + 63) >> 6;
            seg[lg] = alloc64<u64>(w);
            words[lg] = w;
            for (int i = 0; i < cnt >> 6; ++i) seg[lg][i] = ~0ULL;
            if (cnt & 63) seg[lg][cnt >> 6] = (1ULL << (cnt & 63)) - 1;
            ++lg;
            cnt = w;
        } while (cnt > 1);
    }

    void erase(int i) {
        for (int h = 0; h < lg; ++h) {
            seg[h][i >> 6] &= ~(1ULL << (i & 63));
            if (seg[h][i >> 6]) break;
            i >>= 6;
        }
    }

    // min element >= i, or n
    int next(int i) const {
        for (int h = 0; h < lg; ++h) {
            if ((i >> 6) >= words[h]) break;
            u64 x = seg[h][i >> 6] >> (i & 63);
            if (!x) { i = (i >> 6) + 1; continue; }
            i += __builtin_ctzll(x);
            for (int g = h-1; g >= 0; --g) i = 64*i + __builtin_ctzll(seg[g][i]);
            return i;
        }
        return n;
    }

    // max element <= i, or -1
    int prev(int i) const {
        for (int h = 0; h < lg; ++h) {
            if (i < 0) break;
            u64 x = seg[h][i >> 6] << (63 - (i & 63));
            if (!x) { i = (i >> 6) - 1; continue; }
            i -= __builtin_clzll(x);
            for (int g = h-1; g >= 0; --g) i = 64*i + 63 - __builtin_clzll(seg[g][i]);
            return i;
        }
        return -1;
    }
};

int main() {
    int n, k; cin >> n >> k; --k;
    string s; cin >> s;

    int m = 0;
    for (int i = 0; i < n; ++i) m += (i == 0 || s[i] != s[i-1]);
    u32* len = alloc64<u32>(roundup16(m));
    int mk = -1;
    for (int i = 0, j = -1; i < n; ++i) {
        if (j < 0 || s[i] != s[j]) s[++j] = s[i];
        ++len[j];
        if (i == k) mk = j;
    }

    max_tree16 maxt(len, m);
    fast_set alive(m);

    for (int step = 1;; ++step) {
        int p = maxt.argmax();
        if (p == mk) { cout << step; return 0; }

        maxt.erase(p); alive.erase(p);
        int l = alive.prev(p), r = alive.next(p);
        if (0 <= l && r < m && s[l] == s[r]) {
            maxt.add(l, len[r]);
            maxt.erase(r); alive.erase(r);
            if (mk == r) mk = l;
        }
    }
}
