x_1 = 1/2 * (1 + 5/1) # this right here is x_1, given x_0 = 1.

def x(k):
    # Mistake: Forget initial condition! Python of course happily continues on into negative integers, and doesn't know sequences are indexed by natural numbers. This is why I got a RecursionError.
    if k == 0:
        return 1
    x_k_1 = x(k-1)
    return 1/2 * (x_k_1 + 5 / x_k_1) 

k = 0
while abs(x(k+1) - x(k)) > 10 ** (-8):
    k += 1

print(k)
