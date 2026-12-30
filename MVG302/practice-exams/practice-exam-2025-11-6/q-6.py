from sympy import isprime

def is_special_prime(x):
    as_list = [int(x) for x in list(str(x))]
    return isprime(x) and isprime(sum(as_list))

n = 0 # Count of special prime numbers
x = 0 # Count of number evaluate
while n < 1000:
    if is_special_prime(x):
        n += 1
        print(f"{n}st: {x}")
    x += 1

