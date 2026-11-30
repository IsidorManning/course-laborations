from random import random
from math import pi

# If we throw many arrows, the proportion hitting the circle approaches pi/4. Why?
# Answer: Because the distribution is uniform and because:
area_square = 1 * 1
area_circle = pi * 0.5 ** 2
print(f"Area of circle / area of square = pi / 4 is {area_circle / area_square == pi / 4}")

# So the area of the circle divided by that of the square is exactly pi/4, which should be
# approximately the probability of an arrow hitting the circle since the distribution is uniform.

Ns = [1, 100, 1000, 10000, 100000, 1000000] # The number of random points we generate, from 1 to 1 million.

for N in Ns:
    H = 0 # Random points that happen to fall inside the circle, starts at 0.
    for _ in range(N):
        x = random()
        y = random()

        # The unit square's inscribed circle has center (0.5, 0.5) and radius 0.5.
        # Compare squared Euclidean distances to determine whether the point is inside.
        point_inside_circle = (x - 0.5) ** 2 + (y - 0.5) ** 2 <= 0.5 ** 2

        if point_inside_circle:
            H += 1

    pi_approx = 4 * (H / N)
    print(f"Approximation of pi (N = {N}): {pi_approx} (error = {pi_approx - pi}).")
