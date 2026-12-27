"""
# Croatian Open Competition in Informatics, COCI 2010/2011, Contest #2
# E. LUNAPARK
# BOJ 2873
#
# ad-hoc
# Date: 2026.12.27
"""

def main() -> None:
    import sys
    rd = lambda: sys.stdin.readline().rstrip()
    sys.setrecursionlimit(2048)

    n, m = map(int, rd().split())
    a = [list(map(int, rd().split())) for _ in range(n)]

    if n&1:
        two = 'R'*(m-1) + 'D' + 'L'*(m-1) + 'D'
        print(two*(n//2) + 'R'*(m-1))
        return
    if m&1:
        two = 'D'*(n-1) + 'R' + 'U'*(n-1) + 'R'
        print(two*(m//2) + 'D'*(n-1))
        return

    qx, qy = 0, 1
    for x in range(n):
        for y in range(m):
            if (x+y)%2 == 0: continue
            if a[qx][qy] > a[x][y]:
                qx, qy = x, y

    def go(sx, sy, ex, ey):
        if sx+1 == ex and sy+1 == ey:
            return 'DR' if (qx,qy) == (sx,ey) else 'RD'
        dx = ex - sx
        dy = ey - sy
        if sx+1 < qx:
            return 'R'*dy + 'D' + 'L'*dy + 'D' + go(sx+2, sy, ex, ey)
        if sy+1 < qy:
            return 'D'*dx + 'R' + 'U'*dx + 'R' + go(sx, sy+2, ex, ey)
        if qx < ex-1:
            return go(sx, sy, ex-2, ey) + 'D' + 'L'*dy + 'D' + 'R'*dy
        if qy < ey-1:
            return go(sx, sy, ex, ey-2) + 'R' + 'U'*dx + 'R' + 'D'*dx
        raise AssertionError()

    print(go(0, 0, n-1, m-1))


if __name__ == "__main__":
    main()
