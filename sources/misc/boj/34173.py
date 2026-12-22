"""
# 제7회 고려대학교 MatKor Cup: 2025 Summer, The FinAL
# G. PS는 풋살의 약자야
# BOJ 34173
#
# geometry, calculus
# Date: 2026.12.22
"""

def main() -> None:
    import sys
    rd = lambda: sys.stdin.readline().rstrip()
    import math

    for _ in range(int(rd())):
        x1, y1, x2, y2, v = map(int, rd().split())
        if v > 1:
            d = math.hypot(x2-x1, y2-y1)
            u = math.sqrt(v**2 - 1)
            a1 = (d/u**2)**2 * (v**2 * math.acos(1/v) - u)
            a2 = d**2 / (2*u) * (math.exp(math.pi / u) - 1)
            print(a1 + a2)
        else:
            print(-1)


if __name__ == "__main__":
    main()
