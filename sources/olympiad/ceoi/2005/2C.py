"""
# Central Europe Olympiad in Informatics, CEOI 2005, Day 2
# C. Ticket Office
# BOJ 2095
#
# DP, greedy
# Date: 2026.12.11
"""

def main() -> None:
    import sys
    rd = lambda: sys.stdin.readline().rstrip()

    m, L, n = map(int, rd().split())
    b = [0] * (m+1)
    for z in map(int, rd().split()): b[z] = 1

    dp = [(0, 0)] * (m+1)
    for i in range(L, m+1):
        w, k = dp[i-L]
        dp[i] = max(dp[i-1], (w + 1 + b[i-L+1], k - 1))

    w, k = dp[m]
    print(w + min(0, n + k))


if __name__ == "__main__":
    main()
