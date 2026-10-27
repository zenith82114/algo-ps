#pragma once
#include<algorithm>
#include<vector>

template <class T>
std::vector<int> lis(const std::vector<T>& a) {
    const int n = a.size();
    std::vector<T> last;
    std::vector<int> pos(n);

    for (int i = 0; i < n; ++i) {
        auto lb = std::lower_bound(last.begin(), last.end(), a[i]);
        pos[i] = lb - last.begin();
        if (lb == last.end()) last.push_back(a[i]);
        else *lb = a[i];
    }

    int j = last.size() - 1;
    std::vector<int> idx;
    for (int i = n-1; i >= 0 && j >= 0; --i) {
        if (pos[i] == j) idx.push_back(i), --j;
    }
    std::reverse(idx.begin(), idx.end());
    return idx;
}
