import pygame

class Target:
    def __init__(self, pos_x, pos_y):

        self.pos = pygame.math.Vector2(pos_x, pos_y)

class Food(Target):
    def __init__(self, pos_x, pos_y):
        super().__init__(pos_x, pos_y)

        self.radius = 3
        self.color = 'yellow'

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.pos, self.radius)
