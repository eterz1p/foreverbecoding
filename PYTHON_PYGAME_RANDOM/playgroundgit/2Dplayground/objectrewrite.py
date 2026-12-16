import pygame
from settings import WINDOW_WIDTH, WINDOW_HEIGHT, DEFAULT_TOP_SPEED
from random import uniform, choice

vec = pygame.math.Vector2

class Ball:
    def __init__(self, position, radius, color):
        
        self.position = vec(position)
        self.velocity = vec()
        self.acceleration = vec()

        self.radius = radius
        self.color = color

        self.border_color = (0, 0, 0) # black by default
        self.border_width = 5

        self.rect = pygame.Rect(
            self.position[0] - self.radius,
            self.position[1] - self.radius,
            self.radius * 2,
            self.radius * 2,
        )

        self.damp = choice([0.2, 0.4, 0.1, 0.6])
        self.mouse_follow_rate = 0.2
        self.grabbed = False

    def _center_rect(self):
        self.rect.center = self.position

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.position, self.radius)
        pygame.draw.circle(window, self.border_color, self.position, self.radius, self.border_width)
