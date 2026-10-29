#pragma once
#include<algorithm>
#include<limits>
#include<vector>

// Kuhn-Munkres O(n^3) with slack array.
// Given n*n matrix a, returns a permutation p that minimizes \sum a[i][p(i)].
std::vector<int> hungarian(const std::vector<std::vector<long long>>& a) {
    int n = a.size();
    std::vector<long long> fx(n), fy(n, 0), slk(n);
    std::vector<int> mx(n, -1), my(n, -1), py(n), slkx(n);
    std::vector<char> inS(n), inT(n);

    for (int i = 0; i < n; ++i) fx[i] = *std::min_element(begin(a[i]), end(a[i]));

    for (int m = 0; m < n;) {
        std::fill(begin(py), end(py), -1);
        std::fill(begin(inS), end(inS), 0);
        std::fill(begin(inT), end(inT), 0);

        int x = -1;
        for (int i = 0; i < n; ++i) {
            if (mx[i] == -1) { x = i; break; }
        }
        inS[x] = 1;
        for (int j = 0; j < n; ++j) {
            slk[j] = a[x][j] - fx[x] - fy[j];
            slkx[j] = x;
        }

        while (true) {
            int y = -1;
            for (int j = 0; j < n; ++j) {
                if (!slk[j] && !inT[j]) { y = j; break; }
            }
            if (y < 0) {
                long long delta = std::numeric_limits<long long>::max();
                for (int j = 0; j < n; ++j) if (!inT[j]) {
                    delta = std::min(delta, slk[j]);
                }
                for (int i = 0; i < n; ++i) {
                    if (inS[i]) fx[i] += delta;
                    if (inT[i]) fy[i] -= delta;
                }
                for (int j = 0; j < n; ++j) if (!inT[j]) {
                    slk[j] -= delta;
                    if (!slk[j]) y = j;
                }
            }
            py[y] = slkx[y];

            if (my[y] == -1) {
                while (y != -1) {
                    x = py[y];
                    my[y] = x;
                    int yy = mx[x];
                    mx[x] = y;
                    y = yy;
                }
                ++m;
                break;
            }
            else {
                int z = my[y];
                inS[z] = 1, inT[y] = 1;
                for (int yy = 0; yy < n; ++yy) {
                    long long s = a[z][yy] - fx[z] - fy[yy];
                    if (slk[yy] > s) { slk[yy] = s; slkx[yy] = z; }
                }
            }
        }
    }

    return mx;
}
