"""
# 한국정보올림피아드, KOI 2012, 중등부 4. 자동분무기
# BOJ 22021
#
# ad-hoc
# Date: 2026.12.29
"""

def main() -> None:
    import sys
    rd = lambda: sys.stdin.readline().rstrip()

    m = int(rd())
    d = [list(map(lambda x: int(x) - m, rd().split())) for _ in range(8)]

    s = sum(sum(row) for row in d) // 15
    r = [(sum(d[i]) - s) // 7 for i in range(8)]
    c = [(sum(d[i][j] for i in range(8)) - s) // 7 for j in range(8)]

    for i in range(8):
        row = []
        for j in range(8):
            a = r[i] + c[j] - d[i][j]
            row.append('+' if a == 1 else ('-' if a == -1 else '.'))
        print(' '.join(row))


if __name__ == "__main__":
    main()
