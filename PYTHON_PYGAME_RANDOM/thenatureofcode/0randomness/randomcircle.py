import pygame
from random import randint
from perlin_noise import PerlinNoise

WINDOW_WIDTH = 600 * 2
WINDOW_HEIGHT = 400 * 2

FPS = 60

class Circle:
    def __init__(self, x_pos, y_pos):

        self.pos = pygame.math.Vector2(x_pos, y_pos)
        self.radius = 40
        self.color = 'yellow'

        self.tx = 0
        self.ty = 10000

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.pos, self.radius)

    def map_value(self, value, start1, stop1, start2, stop2):
        return start2 + (stop2 - start2) * ((value - start1) / (stop1 - start1))

    def update_pos(self, noise):
        noise_x = noise([self.tx])
        noise_y = noise([self.ty])
        self.pos.x += noise_x * 50
        self.pos.y += noise_y * 50
        print(self.pos.x)
        self.tx += 0.01
        self.ty += 0.01

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()
        self.circles = []

    def create_circle_random_pos(self, multiple=False):
        if not multiple:
            self.circles = []
        circle = Circle(randint(0, WINDOW_WIDTH), WINDOW_HEIGHT // 2)
        self.circles.append(circle)

    def run(self):
        noise = PerlinNoise(octaves=4, seed=997)
        circle = Circle(400, 400)
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN:
                    circle.update_pos(noise)

            
            circle.update_pos(noise)

            self.window.fill('grey18')

            circle.draw(self.window)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
