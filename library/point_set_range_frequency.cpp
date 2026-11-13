#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct sqrt_decomposition {
    int n, B;
    vector<int> a;
    vector<unordered_map<int, int>> mp;

    void increment(int j, int x) {
        ++mp[j].emplace(x, 0).first->second;
    }

    void decrement(int j, int x) {
        auto& m = mp[j];
        auto it = m.find(x);
        if (--it->second == 0) m.erase(it);
    }

    sqrt_decomposition(const vector<int>& a)
        : n(a.size()), B(max(1, (int)sqrt(n))),
          a(std::move(a)), mp((n + B-1)/B) {
        for (int i = 0; i < n; ++i) increment(i/B, a[i]);
    }

    void set(int i, int x) {
        decrement(i/B, a[i]);
        a[i] = x;
        increment(i/B, x);
    }

    int count(int l, int r, int x) {
        int bl = l/B, br = r/B;
        int cnt = 0;
        if (bl == br) {
            for (int i = l; i < r; ++i) cnt += a[i] == x;
            return cnt;
        }
        for (int i = l; i < (bl+1)*B; ++i) cnt += a[i] == x;
        for (int i = br*B; i < r; ++i) cnt += a[i] == x;
        for (int j = bl+1; j < br; ++j) {
            auto& m = mp[j];
            auto it = m.find(x);
            cnt += it == m.end() ? 0 : it->second;
        }
        return cnt;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    sqrt_decomposition sd(a);
    while (q--) {
        int t; cin >> t;
        if (t == 0) {
            int i, x; cin >> i >> x;
            sd.set(i, x);
        }
        else {
            int l, r, x; cin >> l >> r >> x;
            cout << sd.count(l, r, x) << '\n';
        }
    }

    return 0;
}
