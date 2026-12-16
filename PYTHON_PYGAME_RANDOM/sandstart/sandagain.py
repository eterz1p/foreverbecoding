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
   
    def player_add_particle(self, row, col, particle):
        if self.array[row][col] == self.BLANK:
            self.array[row][col] = particle

            if particle == self.SAND:
                self.particles[(row, col)] = Sand(row, col)

            

    def _update_sand_particle(self, row, col, new_array, new_particles, deltarow, deltacol):
        new_array[row + deltarow][col + deltacol] = self.SAND
        new_array[row][col] = self.BLANK
        sand_particle = self.particles[(row, col)]
        sand_particle.update_particle(row + deltarow, col + deltacol)
        new_particles[(row + deltarow, col + deltacol)] = sand_particle

    def _update_sand(self, row, col, new_array, new_particles):
        down, down_left, down_right = self.checks.check_sand(self.array, row, col)
        if down:
            self._update_sand_particle(row, col, new_array, new_particles, 1, 0)
        elif down_left:
            self._update_sand_particle(row, col, new_array, new_particles, 1, -1)
        elif down_right:
            self._update_sand_particle(row, col, new_array, new_particles, 1, 1)
        else:
            new_particles[(row, col)] = self.particles[(row, col)]

    def update(self):
        new_array = self.array.copy()
        new_particles = {}

        for row, col in sorted(self.particles, reverse=True):
            if isinstance(self.particles[(row, col)], Sand):
                self._update_sand(row, col, new_array, new_particles)

        self.array = new_array
        self.particles = new_particles

    def run(self):
        running = True
        while running:
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
                    row, col = self.get_clicked_particle(event.pos)
                    self.player_add_particle(row, col, self.SAND)


                 


            #temps
            print(self.particles)

            self.window.fill('grey18')
            self.update()
            self.render()
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = SandSim(200, 150)
    game.run()