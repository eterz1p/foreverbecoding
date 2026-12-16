import pygame
import numpy as np
from particles import *
from chcecks import Checks

FPS = 60
PARTICLE_SIZE = 5

class SandSim:
    def __init__(self, width, height):

        pygame.init()
        self.window = pygame.display.set_mode((width*PARTICLE_SIZE,height*PARTICLE_SIZE))
        pygame.display.set_caption('SandSim')
        self.clock = pygame.time.Clock()

        self.array = np.zeros((height, width), dtype=np.uint8)
        self.particles = {}

        self.checks = Checks()

        self.BLANK = 0
        self.SAND = 1

    def render(self):
        for row, rowOfparticles in enumerate(self.array):
            for col, particle in enumerate(rowOfparticles):
                color = 'black' if particle == self.BLANK else self.particles[(row, col)].color
                rect = ((col * PARTICLE_SIZE), (row * PARTICLE_SIZE), PARTICLE_SIZE, PARTICLE_SIZE)
                pygame.draw.rect(self.window, color, rect)

    def get_clicked_particle(self, mouse_pos):
        row = mouse_pos[1] // PARTICLE_SIZE
        col = mouse_pos[0] // PARTICLE_SIZE
        return row, col
    
    def player_add_particle(self, mouse_pos, particle):
        row, col = mouse_pos
        if self.array[row][col] == self.BLANK:
            self.array[row][col] = particle

            if particle == self.SAND:
                self.particles[(row, col)] = Sand(row, col)

    def update(self):
        new_array = self.array.copy()
        new_particles = {}

        for row, col in sorted(self.particles, reverse=True):
            if isinstance(self.particles[(row, col)], Sand):
                down, left, right = self.checks.check_sand(self.array, row, col)
                if down:
                    new_array[row+1][col] = self.SAND
                    new_array[row][col] = self.BLANK
                    new_particles[(row+1, col)] = Sand(row+1, col)
                elif left:
                    new_array[row+1][col-1] = self.SAND
                    new_array[row][col] = self.BLANK
                    new_particles[(row+1, col-1)] = Sand(row+1, col-1)
                elif right:
                    new_array[row+1][col+1] = self.SAND
                    new_array[row][col] = self.BLANK
                    new_particles[(row+1, col+1)] = Sand(row+1, col+1)
                else:
                    new_particles[(row, col)] = Sand(row, col)

        self.particles = new_particles
        self.array = new_array

                
        
    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.MOUSEBUTTONDOWN:
                    self.player_add_particle(self.get_clicked_particle(mouse_pos), self.SAND)


            self.window.fill('grey18')
            self.update()
            self.render()
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = SandSim(200, 150)
    game.run()


        
