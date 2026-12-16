import numpy as np
import matplotlib.pyplot as plt

# Define the 3D vertices of a rectangular prism
vertices = np.array([
    [-1, -1,  1], [1, -1,  1], [1,  1,  1], [-1,  1,  1],  # Front face
    [-1, -1, -1], [1, -1, -1], [1,  1, -1], [-1,  1, -1]   # Back face
])

# Orthographic projection: just drop the z-coordinate
projected = vertices[:, :2]  

# Plot the projection
plt.figure(figsize=(5,5))
plt.scatter(projected[:, 0], projected[:, 1], color='red')

# Connect edges of the prism
edges = [(0,1), (1,2), (2,3), (3,0),  # Front face
         (4,5), (5,6), (6,7), (7,4),  # Back face
         (0,4), (1,5), (2,6), (3,7)]  # Connecting front and back

for edge in edges:
    p1, p2 = projected[edge[0]], projected[edge[1]]
    plt.plot([p1[0], p2[0]], [p1[1], p2[1]], 'b')

plt.axhline(0, color='gray', lw=0.5)
plt.axvline(0, color='gray', lw=0.5)
plt.gca().set_aspect('equal')
plt.title("Orthographic Projection of a Prism")
plt.show()