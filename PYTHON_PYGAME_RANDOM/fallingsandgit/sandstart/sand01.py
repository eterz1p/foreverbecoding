import pygame
import numpy as np
from particles import *

FPS = 60
PARTICLE_SIZE = 5

class SandSim:
    def __init__(self, width, height):

        pygame.init()
        self.window = pygame.display.set_mode((width*PARTICLE_SIZE,height*PARTICLE_SIZE))
        self.clock = pygame.time.Clock()

        self.array = np.zeros((width, height), dtype=np.uint8)

        self.AIR = 0
        self.SAND = 1

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False

            self.window.fill('grey18')
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = SandSim(200, 150)
    game.run()


        
