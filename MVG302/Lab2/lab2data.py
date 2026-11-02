def load_digits(filename):
    with open(filename, "r") as file:
        text = file.read()

    digits = []
    for character in text:
        if character.isdigit():
            digits.append(int(character))

    return digits
