from pathlib import Path

cwd = ""

def long_lines(filename, n):
    file = Path(cwd + filename)
    new_file_path = cwd + "long_" + filename + ".txt"
    
    Path(new_file_path).touch()
    new_file = Path(new_file_path)

    with (open(file, "r") as f1, open(new_file, "w") as f2):
        rows = f1.readlines() # Took help here; didn't know about readlines method.
        for i_row in range(len(rows)):
            length = len(rows[i_row])
        # for i_row in range(len(f1)):
            # length = len(f1[i_row])
            if length > n:
                f2.write(f"{i_row + 1} {length}\n")

# The main thing I don't know is whether an opened file can be indexed in this way? Can we index the rows of a text file like this? Moreover, if this is the case, is it zero-indexed (hence the "i_row + 1") or one-indexed?

long_lines("q-5-test", 6)

# Didn't quite get it: there is a bug because the file is just always empty.

