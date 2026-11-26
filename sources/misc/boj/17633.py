"""
# 제곱수의 합 (More Huge)
# BOJ 17633
#
# number theory, integer factorization
# Date: 2024.2.20
"""

from math import gcd
from random import randint

def maybe_prime(n, d, s, a):
    x = pow(a, d, n)
    if x == 1: return True
    for _ in range(s):
        if x == n-1: return True
        x = (x*x)%n
        if x == 1: return False
    return False

def miller_rabin(n):
    if n == 1: return True
    if n == 2: return False
    d, s = n-1, 0
    while ~d&1: d, s = d//2, s+1
    for a in [2, 325, 9375, 28178, 450775, 9780504, 1795265022]:
        if a%n == 0: continue
        if not maybe_prime(n, d, s, a): return False
    return True

def g(x, c, n):
    return ((x*x)+c)%n

def factorize(n):
    factors = []
    while ~n&1:
        factors.append(2)
        n //= 2
    if n <= 1:
        return factors
    if miller_rabin(n):
        return [n]

    p = 1
    while p == 1:
        x, c = randint(0, n-1), randint(0, n-1)
        y = x
        while p == 1:
            x = g(x, c, n)
            y = g(g(y, c, n), c, n)
            p = gcd(n, abs(x - y))
        if p == n: p = 1

    if p != n:
        return factorize(p) + factorize(n//p)
    else:
        p = 3
        while p*p <= n:
            if n%p == 0:
                return [p] + factorize(n//p)
            p += 2
        return [n]

n = int(input())
if n == 1:
    print(1)
    exit(0)
v = sorted(factorize(n))

if len(v)%2 == 0 and all(v[i] == v[i+1] for i in range(0, len(v), 2)):
    print(1)
    exit(0)

if all((p%4 != 3 or v.count(p)%2 == 0) for p in v):
    print(2)
    exit(0)

while n%4 == 0: n //= 4
print(3 if n%8 != 7 else 4)
