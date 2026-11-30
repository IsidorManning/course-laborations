# Används en mäng och undersök om en text är ett pangram
text = "The quick brown fox jumps over the lazy dog."

def is_pangram(sentence):
    text = []
    for char in sentence:
        if char.isalpha():
            text.append(char.lower())
    return len(set(text)) == 26

print(is_pangram(text))

# Undersök om paranteserna i ett matematiskt uttryck är korrekt matchande.
example = "(2+(3*4))"
example_2 = "((2+3)*4"

def is_valid(text):
    stack = []
    for char in text:
        if char == "(":
            stack.append(char)
        if char == ")":
            stack.pop()
    return len(stack) == 0

print(is_valid(example))
print(is_valid(example_2))

