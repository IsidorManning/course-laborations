import math
# s_n+1 = s_n + (-1)^(n+1) / (2(n+1) + 1)
# Base: sum_(k=0)^(n=0) (-1)^0 / (2 * 0 + 1) = 1

# "Mistake": This solution is correct but of course super inefficient as I recalculate terms. Thus I exceed the limit of recursion for python here. We can rewrite it by computing everything inside the while loop. 

# Original naive:

def s_naive(n):
    # Base case:
    if n == 0:
        return 1

    return s_naive(n-1) + ((-1) ** n / (2 * n + 1))

# n = 0
# while abs(math.pi - 4 * s_naive(n)) > 10 ** -6:
#     n += 1

n = 0
s = 1 # Base
# Better:
while abs(math.pi - 4 * s) > 10 ** -6:
    n += 1
    s += (-1) ** n / (2 * n + 1)

print("n =", n)

