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

    def grab_check(self, mouse_pos, left_mouse_pressed):
        
        if left_mouse_pressed and self.rect.collidepoint(mouse_pos):
            self.grabbed = True
        elif not left_mouse_pressed:
            self.grabbed = False

    def add_forces(self, total_force):
        self.acceleration += total_force

    def update(self, total_force, mouse_pos, left_mouse_pressed):

        # reset and apply forces to acceleration
        self.acceleration *= 0
        self.add_forces(total_force)

        # update ball pos and vel based on acc
        self.velocity += self.acceleration
        self.position += self.velocity

        self.check_boundaries()
        self._limit_speed()
        self._center_rect()

    def _center_rect(self):
        self.rect.center = self.position

    
    def _limit_speed(self):
        if self.velocity.length() >= DEFAULT_TOP_SPEED:
            self.velocity.scale_to_length(DEFAULT_TOP_SPEED)

    def check_boundaries(self):
        if self.position.y >= WINDOW_HEIGHT - self.radius:
            self.position.y = WINDOW_HEIGHT - self.radius
            self.velocity.y *= -1 * self.damp
   
        if self.position.y <= 0 + self.radius:
            self.position.y = 0 + self.radius
            self.velocity.y *= -1 * self.damp

        if self.position.x >= WINDOW_WIDTH - self.radius:
            self.position.x = WINDOW_WIDTH - self.radius
            self.velocity.x *= -1 * self.damp

        if self.position.x <= 0 + self.radius:
            self.position.x = 0 + self.radius
            self.velocity.x *= -1 * self.damp

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.position, self.radius)
        pygame.draw.circle(window, self.border_color, self.position, self.radius, self.border_width)


