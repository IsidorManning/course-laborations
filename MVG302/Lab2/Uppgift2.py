from lab2data import load_digits

pi_digits = load_digits("pi.txt")
e_digits = load_digits("e.txt")

def longest_run(digits, d):
  longest = (0, 0, 0)
  start_index = 0
  count = 0

  for i in range(len(digits)):
    if digits[i] == d:
      if count == 0:
        start_index = i
      count += 1
      if count > longest[0]:
        longest = (count, start_index, i)
    else:
      count = 0
  return longest

# print(longest_run([1], 1))
# print(longest_run([1, 1, 1, 1, 1], 1))
# print(longest_run([1, 1, 1, 1, 1], 2))
# print(longest_run([1, 1, 1, 1, 1, 2], 1))
# print(longest_run([1, 1, 1, 1, 1, 2], 2))
# print(longest_run([1, 1, 1, 1, 1, 2], 3))
# print(longest_run([1, 1, 2, 2, 2, 1], 2))

# big_one = [2, 1, 1, 2, 3, 4, 1, 1, 1, 2, 2, 4, 5, 5, 5, 1, 1, 1, 1, 1, 5, 5, 1, 1, 1]
# print("\n")
# print(longest_run(big_one, 1))
# print(longest_run(big_one, 2))
# print(longest_run(big_one, 3))
# print(longest_run(big_one, 4))
# print(longest_run(big_one, 5))

# Lessons: Loop invariants. It is important to define structurally what our variables (longest, count, start_index, etc.) actually mean. 
# They should hold that information no matter where we are in the loop.

def run_counts(digits):
  count = 1
  result = [0]

  for i in range(len(digits) - 1):
    if digits[i] == digits[i + 1]:
      count += 1
    else:
      while len(result) <= count:
        result.append(0)
      result[count] += 1
      count = 1

  # Add last count to results as well
  while len(result) <= count:
    result.append(0)
  result[count] += 1
  
  return result

print(run_counts(pi_digits))
print(run_counts(e_digits))