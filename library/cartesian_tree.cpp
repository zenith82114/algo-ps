#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

// Returns the parent array `p` of the Cartesian tree induced by `a`.
// `p[r] = r` for the root `r`.
// Assumes `a[i]`s are distinct.
vector<int> cartesian_tree(const vector<int>& a) {
    int n = a.size();
    vector<int> lns(n, -1), rns(n, -1);   // nearest smaller
    {
        vector<int> st;
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && a[i] < a[st.back()]) {
                rns[st.back()] = i;
                st.pop_back();
            }
            st.push_back(i);
        }
        st.clear();
        for (int i = n-1; i >= 0; --i) {
            while (!st.empty() && a[i] < a[st.back()]) {
                lns[st.back()] = i;
                st.pop_back();
            }
            st.push_back(i);
        }
    }

    vector<int> p(n);
    for (int i = 0; i < n; ++i) {
        if (lns[i] == -1 && rns[i] == -1) p[i] = i;
        else p[i] = (rns[i] == -1 || a[lns[i]] > a[rns[i]]) ? lns[i] : rns[i];
    }
    return p;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> a(n); for (int& x : a) cin >> x;
    auto p = cartesian_tree(a);
    for (int i : p) cout << i << ' ';
    return 0;
}
