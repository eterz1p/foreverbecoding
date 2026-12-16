import pygame

WINDOW_WIDTH = 600
WINDOW_HEIGHT = 400

FPS = 144

class Wektory:
    def __init__(self, pos_x, pos_y):

        self.pos = pygame.math.Vector2(pos_x, pos_y)

    def update_pos(self, mouse_pos):
        self.pos.x = mouse_pos[0]
        self.pos.y = mouse_pos[1]

class Game:
    def __init__(self):

        self._pygame_init()

    def _pygame_init(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def run(self):

        center_vector = Wektory(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)
        mouse_vector = Wektory(0, 0)

        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False

            # print(center_vector.pos.distance_to(mouse_vector.pos))
            print(mouse_vector.pos - center_vector.pos)

            mouse_vector.update_pos(mouse_pos)      

            self.window.fill('grey18')
            pygame.draw.line(self.window, 'orange', (0, 0), center_vector.pos, 5)
            pygame.draw.line(self.window, 'orange', (0, 0), mouse_vector.pos, 5)
            pygame.draw.line(self.window, 'red', center_vector.pos, mouse_vector.pos, 5)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()