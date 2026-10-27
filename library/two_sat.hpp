#pragma once
#include<algorithm>
#include<vector>

struct two_sat {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> ord, low, stc;
    std::vector<char> on_stc;
    std::vector<int> scc;
    int scc_cnt;

    // 1-indexed variables: X1..Xn
    two_sat(int n)
    : n(n), adj(2*n+1), ord(2*n+1, 0), low(2*n+1), on_stc(2*n+1, 0), scc(2*n+1) {}

    // [1..n] <-> [2n..n+1]
    int neg(int i) { return 2*n+1 - i; }

    // Append "AND (Xi OR Xj)". Use -i for NOT(Xi).
    void add_clause(int i, int j) {
        if (i < 0) i = neg(-i);
        if (j < 0) j = neg(-j);
        adj[neg(i)].push_back(j);
        adj[neg(j)].push_back(i);
    }

    void dfs(int i, int& clk) {
        ord[i] = low[i] = ++clk;
        stc.push_back(i); on_stc[i] = 1;

        for (int j : adj[i]) {
            if (!ord[j]) {
                dfs(j, clk);
                low[i] = std::min(low[i], low[j]);
            }
            else if (on_stc[j]) {
                low[i] = std::min(low[i], ord[j]);
            }
        }
        if (ord[i] == low[i]) {
            ++scc_cnt;

            while (stc.back() != i) {
                int j = stc.back();
                stc.pop_back(); on_stc[j] = 0;
                scc[j] = scc_cnt;
            }
            stc.pop_back(); on_stc[i] = 0;
            scc[i] = scc_cnt;
        }
    }

    // Returns empty if unsatisfiable;
    // otherwise, returns a solution where val[i] = 1 iff variable Xi = TRUE.
    std::vector<char> solve() {
        int clk = 0;
        scc_cnt = 0;
        fill(ord.begin(), ord.end(), 0);
        for (int i = 1; i <= 2*n; ++i) if (!ord[i]) dfs(i, clk);

        std::vector<char> val(n+1, 0);
        for (int i = 1; i <= n; ++i) {
            if (scc[i] == scc[neg(i)]) return {};
            if (scc[i] <  scc[neg(i)]) val[i] = 1;
        }
        return val;
    }
};
