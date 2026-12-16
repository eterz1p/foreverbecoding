import pygame
import time

WINDOW_WIDTH = 600
WINDOW_HEIGHT = 400

FPS = 60

class Simulation:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def update_simulation(self, deltaTime):
        pass

    def run(self):
        running = True
        last_time = time.time()
        while running:
            current_time = time.time()
            second = current_time - last_time
            second /= 1000
            print(second)
            current_tick = pygame.time.get_ticks()
            print(current_tick)
            delta_time = current_tick - last_time
            print(delta_time)

            mouse_pos = pygame.mouse.get_pos()
            self.clock.tick(FPS)

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False

            self.window.fill(color='grey18')
            last_time = current_tick
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Simulation()
    game.run()
        
