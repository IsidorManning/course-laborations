from random import random
import math

def get_biggest_integer(p, q):
  n = 1
  while (abs((p/q) - math.pi) < 0.5 * 10 ** (-n)):
    n += 1
  return n-1

# 2.1
print(f"Compare {355/113} with the real value {math.pi}. So the approximation 355/113 of pi has 6 decimals correct.")

n = get_biggest_integer(355, 113)
print(f"The largest integer n>0 for when this condition holds is n={n}")

# 2.2
# Not gonna bruteforce just try some numbers bru

# 2.3

# We observe that |p/q - pi| = 1/q * |p-q * pi|, so we want to minimize this right-hand side quantity. We can do so by rounding q * pi either up or down.
# This reduces our search space significantly! 

candidates = []
for q in range(1, 113):
    p = round(q * math.pi)
    error = abs(p / q - math.pi)
    candidates.append(((p, q), error))

best = min(candidates, key=lambda x: x[1])
print(f"The best approximation is {best[0][0]}/{best[0][1]}, with error {best[1]} and largest n, n={get_biggest_integer(best[0][0], best[0][1])}")

# Nothing here is better so far.

# 2.4

def is_better(p, q):
  return (abs(p/q - math.pi) < abs(355/113 - math.pi))

q = 113
p = round(q * math.pi)
while not is_better(p, q):
  q += 1
  p = round(q * math.pi)

print(f"A better approximation is {p}/{q}={p/q}, and 355/113={355/113}")
