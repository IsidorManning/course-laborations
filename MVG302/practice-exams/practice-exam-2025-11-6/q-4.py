import matplotlib.pyplot as plt
import numpy as np

fig, ax = plt.subplots()

# Took help: Didnt know how get the color, nor how plt.fill could be used in this way.
for r in range(5):
    for k in range(5):
        if (r + k) % 2 == 0:
            color = "black"
        else:
            color = "white"
        x = [k, k+1, k+1, k]
        y = [r, r, r + 1, r + 1]

        plt.fill(x, y, color=color)

plt.axis("equal")
plt.axis("off")

plt.savefig("q-4-pic")
