def balance(vec):
    if len(vec) < 3:
        return False

    for k in range(len(vec)):
        if sum(vec[0:k]) == sum(vec[k+1:]):
            return True
    return False

print(balance([1,2,3,3,-1,1]))

