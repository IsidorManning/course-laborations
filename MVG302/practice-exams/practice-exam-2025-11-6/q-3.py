def hankel(v):
    n = len(v)
    if n == 0 or n % 2 == 0:
        return []

    hankel = []
    # n is odd
    m = (n + 1) // 2 # always an integer since n is odd
    for i in range(m):
        row_i = [v[x] for x in range(i, m + i)]
        hankel.append(row_i)

    return hankel

print(hankel(["a", "b", "c", "d", "e"]))
