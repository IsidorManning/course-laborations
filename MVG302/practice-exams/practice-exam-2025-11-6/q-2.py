def base2_to_base10(binary_number):
    # Mistake 1: I was mistakenly treating binary_number as a list. I should have converted it first:
    binary_number = [int(x) for x in str(binary_number)]
    base_10 = 0
    for i in range(len(binary_number)):
        if binary_number[i] not in (0, 1):
            return []
        base_digit = len(binary_number) - (i + 1)
        base_10 += binary_number[i] * 2 ** base_digit
    
    return base_10

print(f"101100 -> {base2_to_base10(101100)}")

