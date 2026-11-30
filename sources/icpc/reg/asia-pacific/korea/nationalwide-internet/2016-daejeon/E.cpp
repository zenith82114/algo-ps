/*
 * ICPC, Regionals, Asia Pacific, Korea, Daejeon Nationalwide Internet Competition 2016
 * E. Meteor Shower
 * BOJ 13329
 *
 * sweep line, BBST
 * Date: 2025.1.11
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;

struct vec : vec2<int> {
    vec() {}
    vec(int x, int y) : vec2<int>(x, y) {}
    bool operator<(const vec2& o) const {
        return ccw(*this, o) > 0;
    }
};

array<vec, 100005> s, t;

struct set_elem {
    int id;
    set_elem(int id): id(id) {}
    bool operator<(const set_elem& e) const {
        if (s[id] < s[e.id])
            return ccw(s[id], t[id], s[e.id]) < 0;
        else
            return ccw(s[e.id], t[e.id], s[id]) > 0;
    }
};

set<set_elem> z;
array<set<set_elem>::iterator, 100005> itr;
bitset<100005> chk;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> ev; ev.reserve(2 * n);

    for (int i = 1; i <= n; ++i) {
        s[i] = vec(-1, 0);
        t[i] = vec(+1, 0);
        int m; cin >> m;
        while (m--) {
            vec v; cin >> v;
            s[i] = min(s[i], v);
            t[i] = max(t[i], v);
        }
        ev.emplace_back(+i);
        ev.emplace_back(-i);
    }

    sort(ev.begin(), ev.end(), [] (int i, int j) {
        return (i > 0? s[i] : t[-i]) < (j > 0? s[j] : t[-j]);
    });
    for (int id : ev) {
        if (id > 0) itr[id] = z.emplace(id).first;
        else z.erase(itr[-id]);
        if (!z.empty()) chk.set(z.begin()->id);
    }
    cout << (n - (int)chk.count());
    return 0;
}
