/*
 * 한국정보올림피아드, KOI 2018, 고등부 3. 조화로운 행렬
 * QOJ 23258
 *
 * LIS
 * Date: 2026.10.30
 */

#include<bits/stdc++.h>
#include"library/lis.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int M, N; cin >> M >> N;
    if (M == 2) {
        vector<pair<int, int> > A(N);
        for (auto& [x, y] : A) cin >> x;
        for (auto& [x, y] : A) cin >> y;
        sort(A.begin(), A.end());

        vector<int> v;
        for (auto [x, y] : A) v.push_back(y);
        cout << lis(v).size();
    } else {
        struct iii { int x, y, z; };
        vector<iii> A(N);
        for (iii& a : A) cin >> a.x;
        for (iii& a : A) cin >> a.y;
        for (iii& a : A) cin >> a.z;
        sort(A.begin(), A.end(), [] (const iii& a, const iii& b) {
            return a.x < b.x;
        });

        vector<map<int, int>> last;

        for (int i = 0; i < N; ++i) {
            const auto& [x, y, z] = A[i];

            int l = -1, r = last.size();
            while (l+1 < r) {
                int m = (l + r)>>1;
                auto& s = last[m];
                auto p = s.lower_bound(y);
                (p != s.begin() && prev(p)->second < z ? l : r) = m;
            }
            if (r == (int)last.size()) {
                last.emplace_back();
                last.back().emplace(y, z);
            }
            else {
                auto& s = last[r];
                auto p = s.lower_bound(y);
                while (p != s.end() && p->second > z) p = s.erase(p);
                s.emplace(y, z);
            }
        }

        cout << last.size();
    }

    return 0;
}
