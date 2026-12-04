import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import root_scalar, minimize_scalar
import tkinter as tk
from tkinter import ttk


def kast(x, y0, v0, theta):
    g = 9.81
    a = g / (2 * v0 ** 2 * np.cos(theta) ** 2)
    b = v0 ** 2 * np.sin(2 * theta) / (2 * g)
    c = v0 ** 2 * np.sin(theta) ** 2 / (2 * g)

    return y0 - a * (x - b) ** 2 + c

y0 = 1.85
v0 = 10
theta = 45
theta_rad = np.deg2rad(theta)

# n = 400
# x = np.linspace(0, 14, 400)
# y = kast(x, y0, v0, theta_rad)
# plt.plot(x, y)
# plt.show()

def kastlangd(y0, v0, theta):
    def f(x):
        return kast(x, y0, v0, theta)
    
    # Vi behöver ett intervall som innehåller nollstället.
    left = 0.0
    right = 1.0

    # Gör intervallet större tills projektilen
    # befinner sig under marknivån.
    
    while f(right) > 0:
        right = 2 * right

    solution = root_scalar(f, bracket=[left, right], method="brentq")

    return solution.root

def rita_kastbana(y0, v0, theta, n=400):
    x = np.linspace(0, kastlangd(y0, v0, theta), n)
    y = kast(x, y0, v0, theta_rad)

    plt.plot(x, y)
    plt.show()

# rita_kastbana(y0, v0, theta_rad)

def maxhojd(y0, v0, theta, n=400):
    l = kastlangd(y0, v0, theta)

    def f(x):
        return -kast(x, y0, v0, theta_rad)

    result = minimize_scalar(f, bounds=(0, l), method="bounded")

    # Negate function value since we are minimizing the negative of the function
    return (result.x, -result.fun)


# print(maxhojd(y0, v0, theta_rad))

# Test
# distance = kastlangd(y0, v0, theta)
# x_max, y_max = maxhojd(y0, v0, theta)
# print("Kastlängd:", distance)
# print("Maximal höjd:", y_max)
# rita_kastbana(y0, v0, theta)

# GUI
root = tk.Tk()
root.title("Kastbana")

# Inmatningsfältet för utkasthöjd
ttk.Label(root, text="Utgångshöjd (m):").grid(
    row=0, 
    column=0, 
    padx=5, 
    pady=5
)
height_entry = ttk.Entry(root)
height_entry.grid(row=0, column=1, padx=5, pady=5)
height_entry.insert(0, "1.85")

# Inmatningsfältet för utkasthastighet
ttk.Label(root, text="Hastighet (m/s):").grid(
    row=1, 
    column=0, 
    padx=5, 
    pady=5
)
velocity_entry = ttk.Entry(root)
velocity_entry.grid(row=1, column=1, padx=5, pady=5)
velocity_entry.insert(0, "10")

# Inmatningsfältet för utkastvinkeln
ttk.Label(root, text="Vinkel (grader):").grid(
    row=2, 
    column=0, 
    padx=5, 
    pady=5
)
angle_entry = ttk.Entry(root)
angle_entry.grid(row=2, column=1, padx=5, pady=5)
angle_entry.insert(0, "45")

# När användaren trycker på knappen ska
# programmet
# 1. läsa värdena från inmatningsfälten,
# 2. beräkna nedslagsplats och maxhöjd,
# 3. visa resultatet i fönstret,
# 4. rita kastbanan.

def calculate():
    y0 = height_entry.get()
    v0 = velocity_entry.get()
    angle = angle_entry.get()

    # Error handling
    try:
        y0 = float(y0)
        v0 = float(v0)
        angle = float(angle)
    except ValueError:
        result_label.config(
            text="Fel: skriv numeriska värden."
        )
        return

    if y0 <= 0 or v0 <= 0 or angle <= 0 or angle >= 90:
        result_label.config(
            text="Fel: Låt y0 > 0, v0 > 0 och 0 < vinkel < 90."
        )
        return

    # At this point we know angle is a number.
    theta = np.deg2rad(angle)

    # Beräkna nedslagsplats och maxhöjd
    distance = kastlangd(y0, v0, theta)
    x_max, y_max = maxhojd(y0, v0, theta)
    result_label.config(
        text=(
            f"Kastlängd: {distance:.2f} m\n"
            f"Maximal höjd: {y_max:.2f} m"
        )
    )
    # Rita kastbanan
    rita_kastbana(y0, v0, theta, max=(x_max, y_max))

result_label = ttk.Label(root, text="")
result_label.grid(
    row=3, 
    column=0, 
    columnspan=2,
    padx=5, 
    pady=10
)
button = ttk.Button(
    root,
    text="Beräkna",
    command=calculate
)
button.grid(
    row=4, 
    column=0, 
    columnspan=2,
    padx=5, 
    pady=10
)

root.mainloop()
