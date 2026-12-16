import pygame
import numpy as np
from particles import *

WINDOW_WIDTH = 1280
WINDOW_HEIGHT = 720

FPS = 60

class SimulationGrid:
    def __init__(self, rows, cols):
        
        self.grid = np.zeros((rows, cols), dtype=np.uint8)
        self.particles = {}

        self.AIR = 0
        self.SAND = 1

    def check_down(self, row, col):
        return self.grid[row+1][col] == self.AIR

    def check_down_left(self, row, col):
        return self.grid[row+1][col-1] == self.AIR

    def check_down_right(self, row, col):
        return self.grid[row+1][col+1] == self.AIR


    def add_particle(self, row, col, board, particle):
        board[row][col] = particle

        if particle == self.SAND:
            self.particles[(row, col)] = Sand(row, col)

    def remove_particle(self, board, row, col):
        board[row][col] = self.AIR
        self.particles.pop((row, col))

    def update(self):
        new_board = self.grid.copy()
        
        for row in range(len(self.grid)- 1, -1, -1):
            for col in range(len(self.grid[row])- 1, -1, -1):
                if self.grid[row][col] == self.SAND and row != 39:
                    if self.check_down(row, col):
                        self.remove_particle(new_board, row, col)
                        self.add_particle(row + 1, col, new_board, self.SAND)
                    elif self.check_down_left(row, col):
                        self.remove_particle(new_board, row, col)
                        self.add_particle(row + 1, col - 1, new_board, self.SAND)
                    elif self.check_down_right(row, col):
                        self.remove_particle(new_board, row, col)
                        self.add_particle(row + 1, col + 1, new_board, self.SAND)


        self.grid = new_board

    def update_by_particles(self):

        new_board = self.grid.copy()

        for row in range(len(self.grid)- 1, -1, -1):
            for col in range(len(self.grid[row])- 1, -1, -1):
                if (row, col) in self.particles:
                    pass




class RenderGrid:
    def __init__(self, simulation_grid, window):
        
        self.simulation_grid = simulation_grid
        self.window = window
        self.particle_size = 5


    def render(self):
        for row, rowOfzeros in enumerate(self.simulation_grid.grid):
            for col, zero in enumerate(rowOfzeros):
                color = 'black' if zero == 0 else self.simulation_grid.particles[(row, col)].color
                rect = ((col * self.particle_size), (row * self.particle_size), self.particle_size, self.particle_size)
                pygame.draw.rect(self.window, color, rect)


class Main:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((40*5,40*5))
        self.clock = pygame.time.Clock()
        self.running = True

        self.simulation_grid = SimulationGrid(40, 40)
        self.render_grid = RenderGrid(self.simulation_grid, self.window)

    def get_clicled_cell(self, mouse_pos):
        col = mouse_pos[0] // self.render_grid.particle_size
        row = mouse_pos[1] // self.render_grid.particle_size
        return row, col

    def click_in_bounds(self, row, col):
        return (0 <= row < len(self.simulation_grid.grid) and 0 <= col < len(self.simulation_grid.grid[0]))

    def run(self):
        while self.running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False
                if event.type == pygame.MOUSEBUTTONDOWN:
                    keys = pygame.mouse.get_pressed()
                    if keys[0]:
                        row, col = self.get_clicled_cell(mouse_pos)
                        if self.click_in_bounds(row, col):
                            self.simulation_grid.add_particle(row, col, self.simulation_grid.grid, self.simulation_grid.SAND)
     
            if self.simulation_grid.particles:
                for value in self.simulation_grid.particles.values():
                    print(value.row, value.col)

            print(self.simulation_grid.particles)

            self.window.fill('grey18')
            self.simulation_grid.update()
            self.render_grid.render()
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Main()
    game.run()
        
