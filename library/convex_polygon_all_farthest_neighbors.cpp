#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int n; cin >> n;
        vector<point> p(n);
        for (auto& o : p) cin >> o;
        vector<int> ans(n);

        auto dnc = [&](auto self, int l, int r, int L, int R) {
            if (l > r) return;
            int i = (l + r)/2;
            ll jd = -1;
            int j = -1;
            for (int k = L; k <= R; ++k) {
                if (k < i || i + n <= k) continue;
                ll kd = l2dist_squared(p[i], p[k % n]);
                if (jd < kd) jd = kd, j = k;
            }
            ans[i] = j % n;
            self(self, l, i-1, L, j);
            self(self, i+1, r, j, R);
        };
        dnc(dnc, 0, n-1, 0, 2*n - 2);

        for (int j : ans) cout << j << ' ';
        cout << '\n';
    }

    return 0;
}
