/*
 * ICPC, Regionals, Asia Pacific, Korea, Daejeon Nationalwide Internet Competition 2013
 * D. Dual Priority Queue
 * BOJ 7662
 *
 * interval heap
 * Date: 2024.5.9
 */

#include<bits/stdc++.h>
#include"library/double_ended_priority_queue.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;
    while (t--) {
        int k; cin >> k;
        interval_heap<int> ih(k+2);
        while (k--) {
            char op; int x; cin >> op >> x;
            if (op == 'I') ih.insert(x);
            else if (!ih.empty()) {
                if (x < 0) ih.pop_min(); else ih.pop_max();
            }
        }
        if (ih.empty()) cout << "EMPTY\n";
        else {
            cout << ih.get_max() << ' ';
            cout << ih.get_min() << '\n';
        }
    }

    return 0;
}
