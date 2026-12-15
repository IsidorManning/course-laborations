from random import random
import math

def largest_valid_n(p, q):
    n = 1
    while (abs((p/q) - math.pi) < 0.5 * 10 ** (-n)):
        n += 1
    return n-1

def abs_error(p, q):
    return abs(p/q - math.pi)

# 2.1
print(f"Compare {355/113} with the real value {math.pi}. So the approximation 355/113 of pi satisfies the condition for n=6, with error = {abs_error(355, 113)}.")

n = largest_valid_n(355, 113)
print(f"The largest integer n>0 for when this condition holds is n={n}")

# 2.2
m = 7
q = 10000000
p = round((0.5 * 10 ** (-m) + math.pi) * q)

print(p, q)
print(p/q)

print(largest_valid_n(p, q))

# 2.3

# For each fixed q, |p/q - pi| = |p - q*pi|/q is minimized by rounding q*pi
# to the nearest integer p. This reduces the search to one p for each q.

candidates = []
for q in range(1, 113):
    p = round(q * math.pi)
    error = abs(p / q - math.pi)
    candidates.append(((p, q), error))

best = min(candidates, key=lambda x: x[1])
print(f"The best approximation is {best[0][0]}/{best[0][1]} found, with error {best[1]} and largest n, n={largest_valid_n(best[0][0], best[0][1])}.")

# Thus 333/106 is the best approximation among denominators q < 113.

# 2.4
def is_better(p, q):
    return abs_error(p, q) < abs_error(355, 113)

q = 113
p = round(q * math.pi)
while not is_better(p, q):
    q += 1
    p = round(q * math.pi)

print(f"A better approximation is {p}/{q}={p/q}, with n={largest_valid_n(p, q)}, error = {abs_error(p, q)}.")
