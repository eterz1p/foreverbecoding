import pygame

WINDOW_WIDTH = 600 * 2
WINDOW_HEIGHT = 400 * 2

FPS = 144

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def run(self):

        wektor = pygame.math.Vector2(0, 0)
        center_wektor = pygame.math.Vector2(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)

        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False


            new_vector = (wektor - center_wektor)
            multiplied_vector = (wektor - center_wektor) * 0.5

            if (wektor - center_wektor).magnitude() > 0:
                normalized_vector = (wektor - center_wektor).normalize() * 50


            wektor.update(mouse_pos)

            self.window.fill('grey18')
            pygame.draw.line(self.window, 'orange', center_wektor, wektor, 5)
            pygame.draw.line(self.window, 'tomato', center_wektor, multiplied_vector + center_wektor, 8)
            pygame.draw.line(self.window, 'black', center_wektor, normalized_vector + center_wektor, 10)
            pygame.draw.rect(self.window, 'orange', (0, 0, new_vector.magnitude(), 20))
            pygame.draw.rect(self.window, 'tomato', (0, WINDOW_HEIGHT - 20, multiplied_vector.magnitude(), 20))
            pygame.draw.rect(self.window, 'black', (0, WINDOW_HEIGHT // 2, normalized_vector.magnitude(), 20))
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
