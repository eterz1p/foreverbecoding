import pygame

WINDOW_WIDTH = 600
WINDOW_HEIGHT = 400

FPS = 144

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

        self.pos = 30
        self.pos2 = 40

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN:
                    self.pos += 10

            self.pos2 += 0.025

            self.window.fill('grey18')
            pygame.draw.rect(self.window, 'red', (self.pos, self.pos2, 30, 30))
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
