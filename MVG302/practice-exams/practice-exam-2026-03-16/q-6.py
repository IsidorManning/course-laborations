from sympy import isprime

def is_circular(n):
    list_repr = list(str(n))
    length = len(list_repr)

    if length == 1 and isprime(n):
        return True

    for i in range(length):
        x = []
        for j in range(length):
            x.append(list_repr[(i + j) % length])
            # Mistake 1: Indentation error. I need to check for prime after I have generated a full integer of length "length".
            # if not isprime(int("".join(x))):
            #    return False
        if not isprime(int("".join(x))):
            return False

    return True

print(f"3: {is_circular(3)}\n 17: {is_circular(17)}\n 197: {is_circular(197)}")
l = []

for i in range(1_000_001):
    if is_circular(i):
        l.append(i)

print("Total: ", len(l))
for n in l:
    print(n)

