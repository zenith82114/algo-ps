/*
 * ICPC, Regionals, Asia Pacific, Japan, 2009 Asia Tokyo Regional Contest
 * D. Separate Points
 * QOJ 19648
 *
 * convex hull
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using point = vec2<int>;

bool separable(vector<point>& H1, vector<point>& H2) {
    int M1 = H1.size(), M2 = H2.size();
    bool b1 = false, b2 = false;
    if (M1 < M2) {
        swap(M1, M2);
        swap(H1, H2);
    }
    if (M2 > 1) {
        for (int i = 0; i < M1; ++i) {
            for (int j = 0; j < M2; ++j) {
                if (intersects(H1[i], H1[(i+1)%M1], H2[j], H2[(j+1)%M2]))
                    return false;
            }
        }
        if (M1 > 2) {
            for (int i = 0; !b1 && i < M1; ++i) {
                for (int j = 0; j < M2; ++j) {
                    if (ccw(H1[i], H1[(i+1)%M1], H2[j]) <= 0) {
                        b1 = true; break;
                    }
                }
            }
        }
        if (M2 > 2) {
            for (int j = 0; !b2 && j < M2; ++j) {
                for (int i = 0; i < M1; ++i) {
                    if (ccw(H2[j], H2[(j+1)%M2], H1[i]) <= 0) {
                        b2 = true; break;
                    }
                }
            }
        }
        if (b1 != b2)
            return false;
    }
    else if (M1 > 1) {
        for (int i = 0; i < M1; ++i) {
            auto k = ccw(H1[i], H1[(i+1)%M1], H2[0]);
            if (k < 0)
                return true;
            if (k == 0 && (H1[i]-H2[0]).dot(H1[(i+1)%M1]-H2[0]) <= 0)
                return false;
        }
    }
    return true;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N1, N2; cin >> N1 >> N2;
    for (; N1 | N2; cin >> N1 >> N2) {
        vector<point> G1(N1), G2(N2);
        for (auto& v1 : G1) cin >> v1;
        for (auto& v2 : G2) cin >> v2;
        auto H1 = convex_hull(G1);
        auto H2 = convex_hull(G2);
        cout << (separable(H1, H2) ? "YES\n" : "NO\n");
    }

    return 0;
}
