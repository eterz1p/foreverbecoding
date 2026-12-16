import numpy as np

class Particle:
    def __init__(self, row, col):
        self.row = row
        self.col = col

class Sand(Particle):
    def __init__(self, row, col):
        super().__init__(row, col)
        self.color = 'yellow'

class SandSimulation:
    def __init__(self, width, height):
        # Numeric grid for fast collision checks
        self.grid = np.zeros((height, width), dtype=np.int8)
        # Dictionary to store actual particle objects
        self.particles = {}  # (row, col) -> Particle object
        
        # Constants for grid values
        self.EMPTY = 0
        self.SAND = 1
    
    def add_sand(self, row, col):
        if self.grid[row, col] == self.EMPTY:
            # Update numeric grid
            self.grid[row, col] = self.SAND
            # Store particle object
            self.particles[(row, col)] = Sand(row, col)
    
    def move_particle(self, old_row, old_col, new_row, new_col):
        # Update numeric grid
        self.grid[old_row, old_col] = self.EMPTY
        self.grid[new_row, new_col] = self.SAND
        
        # Update particle object
        particle = self.particles.pop((old_row, old_col))
        particle.row = new_row
        particle.col = new_col
        self.particles[(new_row, new_col)] = particle
    
    def update(self):
        height, width = self.grid.shape
        
        # Check each particle from bottom to top
        for row in range(height-2, -1, -1):
            for col in range(width):
                if self.grid[row, col] == self.SAND:
                    # Check if can fall straight down
                    if self.grid[row + 1, col] == self.EMPTY:
                        self.move_particle(row, col, row + 1, col)
                    # Could add diagonal movement here