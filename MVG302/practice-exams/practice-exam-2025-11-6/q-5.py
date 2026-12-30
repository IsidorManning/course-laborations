from pathlib import Path

def get_words(filename):
    file = Path(filename)
    count = 0
    with open(file, "r") as f:
        lines = f.readlines()
        # Mistake: readlines preserves the newline character \n at the end of each new line. I didn't know this. So it fails because we are comparing like "typ" == "typ\n" which is always false. We can use strip function which removes trailing whitespaces.
        for line in lines:
            line = line.strip()
            # Assuming one word per line
            if line == "typ" or line == "liksom":
                count += 1
        
    return count

print(get_words("q-5-test.txt"))
