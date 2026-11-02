from random import random
from math import pi

# If twe throw many arrows, then the number of arrows hitting the circle wll be pi/4. Why? 
# Answer: Because the distribution is uniform and because:
area_square = 1 * 1
area_circle = pi * 0.5 ** 2
print(f"{area_circle / area_square == pi / 4}")

# So the area of the circle divided by that of the square is exactly pi/4.

Ns = [1, 100, 1000, 10000, 100000, 1000000] # The number of random points we generate, goes from 1 to 1 million.

for N in Ns:
  H = 0 # Random points that happen to fall inside the circle, starts at 0.
  for _ in range(N):
    x = random()
    y = random()

    # Since the side lengths are 1 units, the circle is centered at 0.5. 
    # To compute whether a point is inside the circle or not, we compare euclidean distances.
    point_inside_circle = (x - 0.5) ** 2 + (y - 0.5) ** 2 <= 0.5 ** 2

    if point_inside_circle:
      H += 1

  pi_approx = 4 * (H / N)
  print(f"Approximation of pi (N = {N}): {pi_approx}")
