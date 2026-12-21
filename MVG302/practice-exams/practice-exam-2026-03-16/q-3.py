def is_perm_naive(M):
    n = len(M)
    if n != len(M[0]): # Check if M is square, assuming it is a matrix.
        return False

    # Mistake: I didn't read the instructions carefully enough and didn't realize I had to check both columns and rows. Here I just check columns, but I would allow matrices where multiple 1s are at the same row. I need to check both!
    # checked_columns = set()
    checked_columns = set()
    checked_rows = set()

    for i in range(n):
        for j in range(n):
            if M[i][j] == 1:
                checked_columns.add(j)
                checked_rows.add(i)
                # checked_columns.add(j)
                

    return len(checked_columns) == n and len(checked_rows) == n

A = [[0, 1, 0], [0, 0, 1], [1, 0, 0]]
B = [[0, 1, 0], [0, 0, 1], [0, 1, 0]]
M = [[1, 1, 0], [0, 0, 1], [0, 0, 0]]

print(f"A: {is_perm_naive(A)}\nB: {is_perm_naive(B)}\nM: {is_perm_naive(M)}")

