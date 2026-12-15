import random

def increasing_triple_naive(list):
    for i in range(len(list)):
      a_i = list[i]
      list_2 = list[i + 1:]
      for j in range(len(list_2)):
          a_j = list_2[j]
          if a_i < a_j:
              list_3 = list[j + 1:]
              for k in range(len(list_3)):
                  a_k = list_3[k]
                  if a_j < a_k:
                      return True

    return False

print(increasing_triple_naive([5,4,3,2,1]))


lists = [[random.randint(1, 50) for i in range(1000)] for j in range(20)]

count = 0
for i in range(len(lists)):
    if increasing_triple_naive(lists[i]) == True:
        count += 1

print(count)



# [1,2,3,4,5]
# 1,2,3 (0,1,2) -> 2,3,4 (1,2,3) -> 3,4,5 (2,3,4)
# len = 5
