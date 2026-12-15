from pathlib import Path
import numpy as np
import matplotlib.pyplot as plt

base_path = "./data/"

# Step 1
def read_measurements(filename):
  coordinates = set()

  with open(filename) as file:
    for row in file:
      x, y = map(int, row.split()) # Applies int() to each string
      coordinates.add((x, y))

  return coordinates

# One very interesting thing is the choice of datastructure we use to store coordinates in. 
# I initially tried to use a list. This ended up in O(n^2) time complexity: If we have n coordinates,
# count_pluses loops over every coordinate (linear), is_center checks up to 8 neighboring pixels (constant),
# but then, for each coordinate, is_green reads the entire file again of n coordinates! 
#
# To solve this, I made sure to never re-read the measurements and instead pass around a coordinates parameter.
# Secondly, we use set instead of lists since set is much faster at determining if an element is included in it or not.
# This is because it uses a hash table, and so is_green becomes O(1) instead of an O(n)-search.

# Step 2
def is_green(coordinate, coordinates):
  return coordinate in coordinates

def is_center(coordinate, coordinates):
  x, y = coordinate
  neighbours = [
    (x - 2, y), (x - 1, y), (x + 1, y), (x + 2, y), 
    (x, y - 2), (x, y - 1), (x, y + 1), (x, y + 2)
  ]

  for neighbor in neighbours:
    if not is_green(neighbor, coordinates):
      return False
    
  return True

# Step 3
def count_pluses(filename):
  pluses = 0
  coordinates = read_measurements(filename)

  for coordinate in coordinates:
    if is_center(coordinate, coordinates):
      pluses += 1

  return pluses

# Step 4
folder = Path(base_path + "datafiler")
result = []

for file in folder.iterdir():
  if file.is_file():
    result.append((file.name, count_pluses(base_path + "datafiler/" + file.name)))

# Step 5
only_pluses = [x[1] for x in result]

analyzed = len(result)
total_pluses = np.sum(only_pluses)
median = np.median(only_pluses)
min_pluses = np.min(only_pluses)
names_of_min = [x[0] for x in result if x[1] == min_pluses]
max_pluses = np.max(only_pluses)
names_of_max = [x[0] for x in result if x[1] == max_pluses]

summary = f"""
Antalet analyserade filer: {analyzed}\n
Totala antalet plustecken: {total_pluses}\n
Medelvärdet av antalet plustecken per bild: {total_pluses / analyzed}\n
Medianen av antalet plustecken per bild: {median}\n
Minsta antalet plustecken i någon bild: {min_pluses}\n
Namnen på alla filer som har detta minsta antal: {names_of_min}\n
Största antalet plustecken i någon bild: {max_pluses}\n
Namnen på alla filer som har detta största antal: {names_of_max}
"""
print(summary)

# Step 6
image_file = names_of_min[0]
greens = read_measurements(base_path + "datafiler/" + image_file)
width = 760
height = 580
image = np.zeros((height, width))

for green in greens:
  image[green[1], green[0]] = 1

original = plt.imread(base_path + f"bilder/{image_file[:-4]}.bmp") # The indexing removes the .txt and just gets the name

fig, axes = plt.subplots(1, 2, figsize=(12, 5))

axes[0].imshow(image, cmap="Greens")
axes[0].set_title("Reconstructed image")

axes[1].imshow(original)
axes[1].set_title("Original image")

plt.tight_layout()
plt.savefig("figure.png", dpi=300, bbox_inches="tight")
