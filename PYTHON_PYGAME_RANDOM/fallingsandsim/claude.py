import numpy as np
import pygame
import random

class SandSimulation:
    def __init__(self, width, height):
        self.width = width
        self.height = height
        self.grid = np.zeros((height, width), dtype=int)
        
        # Particle types
        self.EMPTY = 0
        self.SAND = 1
        self.WALL = 2
        
        # Colors for rendering
        self.COLORS = {
            self.EMPTY: (0, 0, 0),      # Black
            self.SAND: (194, 178, 128),  # Sand color
            self.WALL: (128, 128, 128)   # Gray
        }
        
        # Initialize pygame
        pygame.init()
        self.cell_size = 4
        self.screen = pygame.display.set_mode((width * self.cell_size, height * self.cell_size))
        pygame.display.set_caption("Falling Sand Simulation")
        
    def add_particle(self, x, y, particle_type):
        if 0 <= x < self.width and 0 <= y < self.height:
            self.grid[y, x] = particle_type
            self.grid[y+1, x+1] = particle_type
            self.grid[y-1, x-1] = particle_type
            self.grid[y+1, x] = particle_type
            self.grid[y-1, x+1] = particle_type
            
    def update(self):
        # Create a copy of the grid to prevent particles from updating twice in one frame
        new_grid = self.grid.copy()
        
        # Update from bottom to top, left to right
        for y in range(self.height - 2, -1, -1):
            for x in range(self.width):
                if self.grid[y, x] == self.SAND:
                    # Check directly below
                    if self.grid[y + 1, x] == self.EMPTY:
                        new_grid[y + 1, x] = self.SAND
                        new_grid[y, x] = self.EMPTY
                    
                    # Check diagonally below
                    elif x > 0 and self.grid[y + 1, x - 1] == self.EMPTY:
                        new_grid[y + 1, x - 1] = self.SAND
                        new_grid[y, x] = self.EMPTY
                    elif x < self.width - 1 and self.grid[y + 1, x + 1] == self.EMPTY:
                        new_grid[y + 1, x + 1] = self.SAND
                        new_grid[y, x] = self.EMPTY
        
        self.grid = new_grid
        
    def draw(self):
        self.screen.fill((0, 0, 0))
        
        for y in range(self.height):
            for x in range(self.width):
                if self.grid[y, x] != self.EMPTY:
                    pygame.draw.rect(
                        self.screen,
                        self.COLORS[self.grid[y, x]],
                        (x * self.cell_size, y * self.cell_size, self.cell_size, self.cell_size)
                    )
                    
        pygame.display.flip()
        
    def run(self):
        clock = pygame.time.Clock()
        running = True
        
        while running:
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                elif event.type == pygame.MOUSEBUTTONDOWN:
                    # Add sand particles when clicking
                    pos = pygame.mouse.get_pos()
                    x, y = pos[0] // self.cell_size, pos[1] // self.cell_size
                    self.add_particle(x, y, self.SAND)
                elif event.type == pygame.MOUSEMOTION and event.buttons[0]:
                    # Add sand particles when dragging
                    pos = pygame.mouse.get_pos()
                    x, y = pos[0] // self.cell_size, pos[1] // self.cell_size
                    self.add_particle(x, y, self.SAND)
            
            self.update()
            self.draw()
            print(self.grid)
            clock.tick(60)
            
        pygame.quit()

# Create and run the simulation
if __name__ == "__main__":
    sim = SandSimulation(200, 250)
    
    # Add some walls for demonstration
    # for x in range(sim.width):
    #     sim.add_particle(x, sim.height - 1, sim.WALL)
    
    # Add some diagonal walls
    for i in range(30):
        sim.add_particle(50 + i, 100 + i, sim.WALL)
        sim.add_particle(150 - i, 100 + i, sim.WALL)
    
    sim.run()