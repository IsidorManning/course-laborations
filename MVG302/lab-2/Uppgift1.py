from lab2data import load_digits

pi_digits = load_digits("./pi.txt")
e_digits = load_digits("./e.txt")

def digit_counts(digits):
    counts = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
    for digit in digits:
        counts[digit] += 1
    return counts

print(f"The counts of the digits in pi: {digit_counts(pi_digits)}")
print(f"The counts of the digits of e: {digit_counts(e_digits)}")

# Both pi and e seem to be normal.
