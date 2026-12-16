import pygame
import math

WINDOW_WIDTH = 500
WINDOW_HEIGHT = 500

FPS = 144

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

        self.pos = pygame.math.Vector2(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)
        self.points = self.find_points()

    def draw(self):
        pygame.draw.circle(self.window, 'yellow', self.pos, 1, 1)
        pygame.draw.circle(self.window, 'yellow', self.pos, 100, 1)
        for point in self.points:
            pygame.draw.circle(self.window, 'red', point, 5)

    def find_points(self):
        points = []
        for angle in range(0, 360, 45):
            angle_rad = math.radians(angle)
            pt_x = self.pos[0] + 95 * math.sin(angle_rad)
            pt_y = self.pos[1] - 95 * math.cos(angle_rad)
            points.append((pt_x, pt_y))
        return points

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False

            print(mouse_pos)

            self.window.fill('grey18')
            self.draw()
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()