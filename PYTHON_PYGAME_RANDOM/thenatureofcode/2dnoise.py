import numpy as np
import matplotlib.pyplot as plt
from perlin_noise import PerlinNoise

# Set up Perlin noise generator
noise = PerlinNoise(octaves=4, seed=434244)  # Adjust octaves for more detail

print(noise([0.001, 0.002]))
# Define grid size
width, height = 3, 3

# Generate 2D Perlin noise
perlin_grid = np.array([[noise([i/width, j/height]) for j in range(height)] for i in range(width)])


array = []
for x in range(width):
    for y in range(height):
        array.append(noise([y/height, x/width]))
        
print(array)
print(perlin_grid)

# Normalize values between 0 and 1 (optional)
perlin_grid = (perlin_grid - perlin_grid.min()) / (perlin_grid.max() - perlin_grid.min())

# # Display the noise as an image
# plt.imshow(perlin_grid, cmap='gray')
# plt.colorbar()
# plt.show()




board = [[noise([y/width, x/height]) for x in range(height)] for y in range(width)]
print(board)

