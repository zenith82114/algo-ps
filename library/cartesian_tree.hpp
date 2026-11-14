#pragma once
#include<vector>

// Returns the parent array `p` of min-Cartesian tree induced by `a`.
// `p[r] = r` for the root `r`.
// Equal values will form a rightward chain.
template <class T>
std::vector<int> cartesian_tree(const std::vector<T>& a) {
    int n = a.size();
    std::vector<int> p(n);
    std::vector<int> st; st.reserve(n);

    for (int i = 0; i < n; ++i) {
        int last = -1;
        while (!st.empty() && a[st.back()] > a[i]) {
            last = st.back();
            st.pop_back();
        }
        if (!st.empty()) p[i] = st.back();    // right child
        if (last != -1) p[last] = i;          // left child
        st.push_back(i);
    }
    int r = st.front(); p[r] = r;

    return p;
}
