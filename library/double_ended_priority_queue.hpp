#pragma once
#include<algorithm>
#include<cassert>
#include<utility>
#include<vector>

template <class T>
struct interval_heap {
private:
    std::vector<T> l, r;
    int sz;
    bool odd;

    inline int pa(int i) { return i>>1; }
    inline int lc(int i) { return 2*i; }
    inline int rc(int i) { return 2*i+1; }

public:
    interval_heap(int max_sz): l(max_sz), r(max_sz), sz(0), odd(false) {}

    bool empty() { return sz == 0; }

    size_t size() { return sz; }

    void insert(T x) {
        if (odd) {
            r[sz] = x;
            if (l[sz] > r[sz]) std::swap(l[sz], r[sz]);
        }
        else {
            l[++sz] = x;
            if (sz > 1 && !odd) {
                if (l[sz] < l[pa(sz)]) std::swap(l[sz], l[pa(sz)]);
                else if (l[sz] > r[pa(sz)]) std::swap(l[sz], r[pa(sz)]);
            }
        }

        int j = odd ? sz : pa(sz);
        for (int i = j; i > 1 && l[pa(i)] > l[i]; i = pa(i)) std::swap(l[pa(i)], l[i]);
        for (int i = j; i > 1 && r[pa(i)] < r[i]; i = pa(i)) std::swap(r[pa(i)], r[i]);
        odd = !odd;
    }

    T get_min() {
        assert(sz > 0);
        return l[1];
    }

    void pop_min() {
        assert(sz > 0);
        l[1] = l[sz];
        if (odd) --sz; else l[sz] = r[sz];

        for (int i = 1, j = 1; i <= sz; i = j) {
            j = i;
            if (lc(i) <= sz && l[j] > l[lc(i)]) j = lc(i);
            if (rc(i) <= sz && l[j] > l[rc(i)]) j = rc(i);
            if (j != i) {
                std::swap(l[i], l[j]);
                if (l[j] > r[j]) std::swap(l[j], r[j]);
            }
            else break;
        }
        odd = !odd;
    }

    T get_max() {
        assert(sz > 0);
        return (sz == 1 && odd) ? l[1] : r[1];
    }

    void pop_max() {
        assert(sz > 0);
        r[1] = odd ? l[sz--] : r[sz];

        for (int i = 1, j = 1; i <= sz; i = j) {
            j = i;
            if (lc(i) <= sz && r[j] < r[lc(i)]) j = lc(i);
            if (rc(i) <= sz && r[j] < r[rc(i)]) j = rc(i);
            if (j != i) {
                std::swap(r[i], r[j]);
                if (l[j] > r[j]) std::swap(l[j], r[j]);
            }
            else break;
        }
        odd = !odd;
    }
};
