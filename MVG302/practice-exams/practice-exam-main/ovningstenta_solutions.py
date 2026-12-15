import numpy as np
import matplotlib.pyplot as plt
from pathlib import Path

# 1
n = 1
sum_1 = 1 / n
sum_2 = 1 / (n ** 3)
while sum_1 * sum_2 < 10:
    n += 1
    sum_1 += 1 / n
    sum_2 += 1 / (n ** 3)

print(f"n = {n - 1}")

# 2
def perm(vec)
    permed = []
    for i in range(len(vec)):
        j = len(vec) - i
        if j <= i:
            return permed
        if vec[i] <= vec[j]:
            first = i 
            last = j
        else:
            first = j
            last = i
        permed.insert(i, [vec[first], vec[last]])

    return permed

# 3
def interval(M, a, b)
    for i in range(len(M)):
        for j in range(len(M[0])):
            if not a <= M[i][j] or not M[i][j] <= a:
                return False
    return True

# 4

# 5
def convert(path)
    folder = Path(path)
    for item in folder.iterdir():
        name = item.name
        if item.is_file() and name.endswith(".dat"):
            dat_path = path + "/" + name
            dat = Path(dat_path)
            conv_path = path + f"/{name.split(".")[0]}.conv"
            conv = Path(conv_path)
            conv.touch()
            
            with (dat.open("r") as f1, conv.open("w") as f2):
                for row in dat:
                    numbers = row.split()
                    conv.write_text(f"{numbers[1]} {numbers[0]}\n")

# 6



# 6
