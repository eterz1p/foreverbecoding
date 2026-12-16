import pygame
import numpy as np
from particles import *
from chcecks import Checks

FPS = 60
PARTICLE_SIZE = 20

class Cell:
    def __init__(self):
        self.black = True

class SandSim:
    def __init__(self, width, height):

        pygame.init()
        self.window = pygame.display.set_mode((width*PARTICLE_SIZE,height*PARTICLE_SIZE))
        pygame.display.set_caption('SandSim')
        self.clock = pygame.time.Clock()

        self.array = np.empty((height, width), dtype=object)
        for x in range(height):
            for y in range(width):
                self.array[x][y] = Cell()

    def render(self):
        for row, rowOfparticles in enumerate(self.array):
            for col, cell in enumerate(rowOfparticles):
                color = 'black' if col % 2 == 0 else 'red'
                rect = ((col * PARTICLE_SIZE), (row * PARTICLE_SIZE), PARTICLE_SIZE, PARTICLE_SIZE)
                pygame.draw.rect(self.window, color, rect)

    def get_clicked_cell(self, mouse_pos):
        row = mouse_pos[1] // PARTICLE_SIZE
        col = mouse_pos[0] // PARTICLE_SIZE
        print(mouse_pos[1] % PARTICLE_SIZE, mouse_pos[0] % PARTICLE_SIZE)
        return row, col

    def run(self):
        running = True
        while running:
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
                    row, col = self.get_clicked_cell(pygame.mouse.get_pos())
                    self.array[row][col].black = False

            self.window.fill('grey18')
            self.render()
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = SandSim(40, 20)
    game.run()