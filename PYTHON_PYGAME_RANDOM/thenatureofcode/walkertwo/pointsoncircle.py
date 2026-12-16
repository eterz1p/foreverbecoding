import pygame
import math
from random import randint

WINDOW_WIDTH = 500
WINDOW_HEIGHT = 500

FPS = 144

ANGLES = [0, 45, 90, 135, 180, 225, 270, 315]

EIGHT_DIRECTIONS = {
    'N': 0,    # North
    'NE': 45,  # Northeast
    'E': 90,   # East
    'SE': 135, # Southeast
    'S': 180,  # South
    'SW': 225, # Southwest
    'W': 270,  # West
    'NW': 315  # Northwest
}

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()
        self.center = self.window.get_rect().center

        self.pos = pygame.math.Vector2(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)
        self.points = self.find_points()
        self.vector_points = self.vec_points()
        print(self.points)
        print(self.vector_points)

    def draw(self):
        pygame.draw.circle(self.window, 'yellow', self.pos, 1, 1)
        pygame.draw.circle(self.window, 'yellow', self.pos, 100, 1)
        for point, second in self.points:
            pygame.draw.circle(self.window, 'red', (point, second), 5)

    def vec_points(self):
        points = []
        for angle in ANGLES:
            randomnumber = randint(200, 201)
            vec = pygame.math.Vector2(0, -randomnumber).rotate(angle)
            pt_x, pt_y = self.center[0] + vec.x, self.center[1] + vec.y
            points.append((pt_x, pt_y))
        return points

    def find_points(self):
        points = []
        for angle in range(0, 360, 45):
            angle_rad = math.radians(angle)
            pt_x = self.pos[0] + 200 * math.sin(angle_rad)
            pt_y = self.pos[1] - 200 * math.cos(angle_rad)
            points.append((pt_x, pt_y))
        return points

    def run(self):
        vector = pygame.math.Vector2(0, -120).rotate(135)
        new_lenght = vector.length() 
        print(new_lenght)
        vector.scale_to_length(new_lenght)
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False

            print(vector)


            self.window.fill('grey18')
            self.draw()
            pygame.draw.circle(self.window, 'blue', vector, 5)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()