import matplotlib.pyplot as plt
import numpy as np

# Below is the initial function I had, where I didn't really understand how to use plots.
def ngon_in_circle(n):
    circle = plt.Circle((0,0), 1)
    plt.plot(circle)

    # Took help: didn't quite know how to generate an n-gon in matplotlib.
    t = np.linspace(0, 2 * np.pi, n)
    plt.plot(np.cos(t), np.sin(t))

    plt.axis("equal")
    plt.axis("off")
    plt.show()

def ngon_in_circle(n):
    fig, ax = plt.subplots()

    circle = plt.Circle((0, 0), 1, fill=False) # Need no fill here.
    ax.add_patch(circle)

    t = np.linspace(0, 2 * np.pi, n + 1) # We add n + 1 since linspace includes the endpoint!
    ax.plot(np.cos(t), np.sin(t))

    plt.axis("equal")
    plt.axis("off")

    plt.savefig("q-4-plot")

ngon_in_circle(5)

# Need to practice and remember how matplotlib works. Didn't quite understand how to plot multiple things on one plot as well. This is where we just call .plot multiple times; we do not use subplots. Moreover,
