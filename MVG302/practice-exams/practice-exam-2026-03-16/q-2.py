from threading import local


def is_maximum(first, second, third):
    return first < second and second > third

def local_max(vec):
    if len(vec) < 3:
        return 0

    count = 0
    
    for i in range(len(vec)):
        if i == 0 or i == len(vec) - 1:
            continue
        if is_maximum(vec[i - 1], vec[i], vec[i + 1]):
            count += 1

    return count

print(local_max([1, 3, 2, 5, 4, 4, 6]))

