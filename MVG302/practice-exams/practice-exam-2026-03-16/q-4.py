import matplotlib.pyplot as plt
import numpy as np

n = int(input("Skriv in ett tal större än 1: "))

n_list = np.arange(1, n + 1)

fig, ax = plt.subplots()

for i in range(n):
    for j in range(n):
        x_0, y_0 = n_list[i], n_list[j]
        r = 0.1 * (x_0 + y_0)
        t = np.linspace(0, 2 * np.pi, 100)
        ax.plot(x_0 + r * np.cos(t), y_0 + r * np.sin(t))
        # Mistake 1: Didn't really recall how to parameterize a circle with a (x,y)-center...
        # t = np.linspace(0, 1, 100)
        # ax.plot(r * np.cos(t) - x_0, r * np.sin(t) - y_0)

# Feedback and improvements: I should set aspect to be equal so that we unsure that one unit on the x axis has the same length as a one unit on the y axis. I should also turn on grids.
ax.set_aspect("equal")
ax.grid(True)

plt.savefig("q-5-pic")
