import math 

n = 1
p_n = math.sqrt(2) / 2 # At this point p_n = p_1
a = p_n # Keep track of last term

while (abs(2 / math.pi - p_n) > 10 ** (-10)):
    # Mistake: I used the following:
    # p_n = p_n * (math.sqrt(2 + p_n * 2)) / 2
    # This works for p_2 but not after, since we are including the whole expression inside the wrote. We only need the last term, not the whole product. So introduce a separate variable to keep track of it.
    a = math.sqrt(2 + a * 2) / 2
    n += 1
    p_n = p_n * a

print(f"n={n}")
