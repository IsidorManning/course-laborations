def diag_dom(M): # M \in M_{n}(\mathbb{R})
    n = len(M)
    if n != len(M[0]):
        return False # I guess we are assuming that M is *a* matrix...
    for i in range(n):
        diagonal = abs(M[i][i])
        
        row_sum = 0
        for j in range(n):
            # row_sum = 0 Mistake 1: Here I reset the row sum after each element. I never accumulate the sum. We should move this outside of this loop and reset it per row!
            if i == j:
                continue
            else:
                row_sum += abs(M[i][j])

        if row_sum >= diagonal:
            return False

    return True

A = [
        [4, 1, 0],
        [-1, 3, 1],
        [0, 2, 5]
    ]   

B = [
        [4, 1, 0],
        [-5, 3, 1],
        [0, 2, 5]
    ]

print(f"A: {diag_dom(A)}\nB: {diag_dom(B)}")


