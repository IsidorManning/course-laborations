from pathlib import Path

def is_balanced(vec):
    stack = set()
    for i in range(len(vec)):
        if vec[i] == "(":
            stack.add("(")
        elif vec[i] == ")" and len(stack) != 0:
            stack.pop()
        # Mistake 1: I didn't handle the edge case where a set can be empty for a non-balanced expression. This could result in trying to pop from an empty set.
        # elif vec[i] == ")":
        #    stack.pop()
    print (len(stack) == 0)
    return len(stack) == 0


def kolla_paranteser(filnamn):
    file = Path(filnamn)
    with open(file, "r") as f:
        lines = f.readlines()
        for i in range(len(lines)):
            if not is_balanced(lines[i]):
                return False

    return True

print(kolla_paranteser("q-5-test.txt"))
