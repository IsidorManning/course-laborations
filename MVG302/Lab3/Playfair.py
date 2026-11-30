# Step 1
alphabet = "ABCDEFGHIJKLMNOPRSTUVWXYZ"

def into_key(text):
    transformed = ""
    for char in text:
        char = char.upper() # Works nicely since symbols and numers are ignored
        if char not in alphabet: continue
        elif char in transformed: continue 
        transformed += char

    return transformed

print(into_key("Playfair example!"))
print(into_key("Banan 123"))
print(into_key("QUIZ"))


# Step 2
def playfair_matrix(key):
    result = [
            ["", "", "", "", ""],
            ["", "", "", "", ""],
            ["", "", "", "", ""],
            ["", "", "", "", ""],
            ["", "", "", "", ""],
            ]
    col_i = 0
    row_i = 0
    # Keep the key first, then add each remaining alphabet letter once to fill the matrix.
    # removes duplicate chars while preserving their order. Place the key's letters first,
    # followed by unused alphabet letters.
    for char in "".join(dict.fromkeys(key + alphabet)):
        if col_i == 5:
            col_i = 0
        row_i += 1

        if row_i == 5: 
            break

        result[row_i][col_i] = char
        col_i += 1

    return result

play_fair_matrix = playfair_matrix(into_key("Playfair example!"))
print(play_fair_matrix)


# Step 3
def into_plaintext(text):
    transformed = ""
    for char in text:
        char = char.upper() # Works nicely since symbols and numers are ignored
        if char not in alphabet: continue
        transformed += char

    # We will convert the string (which is immutable) to a list (which is mutable)
    transformed = list(transformed)

    for i in range(len(transformed)):
        if i == len(transformed) - 1:
            break
        if transformed[i] == transformed[i + 1]:
            transformed.insert(i + 1, "X") # Here we need mutability

    result = []
    # Use modulo 2 to add a space after every second character, forming the pairs.
    for i in range(len(transformed)):
        result.append(transformed[i])
        if i == len(transformed) - 1:
            break
        elif i % 2 == 1:
            result.append(" ")

    if len(transformed) % 2 == 1:
        result.append("X") # Add the last X if the length is odd and we have a single last char.

    return "".join(result)


print(into_plaintext("Hide the gold in the tree stump!"))

# Step 4
def find_position(char, matrix):
    for i in range(len(matrix)):
        for j in range(len(matrix[0])):
            if matrix[i][j] == char:
                return i, j

def encrypt_pair(pair, matrix):
    encrypted_pair = ["", ""]
    row_0, col_0 = find_position(pair[0], matrix)
    row_1, col_1 = find_position(pair[1], matrix)

    if row_0 == row_1:
        # Move columns right
        encrypted_pair[0] = matrix[row_0][(col_0 + 1) % 5]
        encrypted_pair[1] = matrix[row_1][(col_1 + 1) % 5]

    elif col_0 == col_1:
        # Move rows down
        encrypted_pair[0] = matrix[(row_0 + 1) % 5][col_0]
        encrypted_pair[1] = matrix[(row_1 + 1) % 5][col_1]
    else:
        # Rectangle rule
        encrypted_pair[1] = matrix[row_1][col_0]
        encrypted_pair[0] = matrix[row_0][col_1]

    return "".join(encrypted_pair)

# Step 5

def encrypt_text(text, key):
    play_fair_matrix = playfair_matrix(into_key(key))
    plaintext = into_plaintext(text)

    encrypted_pairs = []
    for pair in plaintext.split():
        encrypted_pairs.append(encrypt_pair("".join(pair), play_fair_matrix))

    return "".join(encrypted_pairs)

print("Encrypting 'HIDE THE GOLD IN THE TREE STUMP': " + encrypt_text("HIDE THE GOLD IN THE TREE STUMP", "PLAYFAIR EXAMPLE"))

# Step 6 and 7

def decrypt_pair(pair, matrix):
    decrypted_pair = ["", ""]
    row_0, col_0 = find_position(pair[0], matrix)
    row_1, col_1 = find_position(pair[1], matrix)

    if row_0 == row_1:
        # Move columns right
        decrypted_pair[0] = matrix[row_0][(col_0 - 1) % 5]
        decrypted_pair[1] = matrix[row_1][(col_1 - 1) % 5]

    elif col_0 == col_1:
        # Move rows down
        decrypted_pair[0] = matrix[(row_0 - 1) % 5][col_0]
        decrypted_pair[1] = matrix[(row_1 - 1) % 5][col_1]
    else:
        # Rectangle rule
        decrypted_pair[1] = matrix[row_1][col_0]
        decrypted_pair[0] = matrix[row_0][col_1]

        return "".join(decrypted_pair)

def decrypt_text(text, key):
    play_fair_matrix = playfair_matrix(into_key(key))

    decrypted_pairs = []
  # Step through the text two characters at a time, decrypt each pair, and collect the decrypted chunks.
    for i in range(0, len(text), 2):
        decrypted_pairs.append(decrypt_pair(text[i:i+2], play_fair_matrix))

    return "".join(decrypted_pairs)

def playfair(text, key, crypt):
    if crypt == True:
        return encrypt_text(text, key)
    else:
        return decrypt_text(text, key)

print("Decrypting 'BMNDZBXDKYBEJVDMUIXMMNUVIF': " + decrypt_text("BMNDZBXDKYBEJVDMUIXMMNUVIF", "PLAYFAIR EXAMPLE"))

print(playfair("FLAPJBCZFAEMAUHJNREPGPDVUNLINGNWSRMCABAHTNOREPFESGFSEMBSAHGOHJNREPGPDVUNCRAJLAEMHJNGSRPAAMNEXUULHDLEDZ", "NOPRESSURENODIAMONDS", crypt=False))
