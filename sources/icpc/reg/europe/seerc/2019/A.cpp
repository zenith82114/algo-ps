/*
 * ICPC, Regionals, Europe, Southeastern Europe Regional Contest, SEERC 2019
 * A. Max or Min
 * QOJ 2371
 *
 * ad-hoc; segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;

vector<int> loc[int(2e5)+1];

int Map(int f, int x) { return f == -1 ? x : f; }
int Compose(int f, int g) { return f == -1 ? g : f; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        loc[x].push_back(i);
    }

    vector<int> v(n); iota(v.begin(), v.end(), 0);
    dual_segment_tree<int, int, Map, Compose, integral_constant<int, -1>{}> segt(v);

    vector<int> a(n, 1), len(n, 1);
    int sumz = 0;

    for (int x = 1; x <= m; ++x) {
        if (loc[x].empty()) {
            cout << -1 << ' ';
            continue;
        }

        for (int i : loc[x]) {
            int p = segt.get(i);

            if (p + len[p] == i+1) {
                sumz += (len[p] - 1)/2 - len[p]/2;
                --len[p];
            } else {
                sumz += (i - p)/2 + (p + len[p] - 1 - i)/2 - len[p]/2;
                segt.apply(i+1, p + len[p], i+1);
                len[i+1] = p + len[p] - 1 - i;
                len[p] = i - p;
            }

            a[i] = 0;
            len[i] = 0;
            segt.apply(i, i+1, i);
        }

        int ans = n - (int)loc[x].size() + sumz;
        if (a[0] * a[n-1] == -1) {
            int p = segt.get(n-1);
            ans += (len[0] + len[p])/2 - len[0]/2 - len[p]/2;
        }
        cout << ans << ' ';

        for (int i : loc[x]) {
            a[i] = -1;
            len[i] = 1;
            segt.apply(i, i+1, i);

            if (i+1 < n && a[i+1] == 1) {
                sumz += (len[i+1] + 1)/2 - len[i+1]/2;
                segt.apply(i+1, i + len[i+1] + 1, i);
                len[i] = len[i+1] + 1;
                len[i+1] = 0;
            }

            if (i > 0 && a[i-1] == 1) {
                int p = segt.get(i-1);

                sumz += (len[p] + len[i])/2 - len[p]/2 - len[i]/2;
                segt.apply(i, i + len[i], p);
                len[p] += len[i];
                len[i] = 0;
            }
        }
    }

    return 0;
}
