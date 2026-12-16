import pygame
from random import randint
from rewrite import Slider

WINDOW_WIDTH = 1200
WINDOW_HEIGHT = 800

FPS = 144

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()
        self.slider = Slider(position=(WINDOW_WIDTH//2.5, WINDOW_HEIGHT//2), color=(255, 255, 255), height=40, width=240, min_value=0, max_value=359)

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False                              
                self.slider.check_events(event)


            self.window.fill('grey18')
            self.slider.update(self.window, mouse_pos)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
