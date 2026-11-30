/*
 * Google Code Jam 2015 Round 2
 * C. Bilingual
 * BOJ 12144
 *
 * s-t mincut
 * Date: 2025.11.22
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int TC; cin >> TC;
    for (int tc = 1; tc <= TC; ++tc) {
        int n; cin >> n >> std::ws;
        vector<vector<string>> sentences(n);
        vector<string> words;
        for (int i = 0; i < n; ++i) {
            string s; getline(cin, s);
            stringstream ss(s);
            while (ss.peek() != EOF) {
                string w; ss >> w;
                sentences[i].push_back(w);
                words.push_back(w);
            }
        }
        sort(words.begin(), words.end());
        const int m = words.size();

        max_flow<int> mf(n + 2*m);

        for (int j = 0; j < m; ++j) {
            mf.add_edge(n + 2*j, n + 2*j + 1, 1);
        }
        for (int i = 0; i < n; ++i) {
            for (auto& w : sentences[i]) {
                int j = lower_bound(words.begin(), words.end(), w) - words.begin();
                mf.add_edge(i, n + 2*j, INT_MAX);
                mf.add_edge(n + 2*j + 1, i, INT_MAX);
            }
        }
        cout << "Case #"<<tc<<": "<< mf.flow(0, 1) << '\n';
    }

    return 0;
}
