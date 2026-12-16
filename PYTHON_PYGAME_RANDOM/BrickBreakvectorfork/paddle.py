import pygame
from settings import WINDOW_HEIGHT, WINDOW_WIDTH, PADDLE_BOTTOM_PADDING, PADDLE_SPEED_LIMIT, PADDLE_FRICTION, PADDLE_ACCELERATION
vec = pygame.math.Vector2

class Paddle:
    def __init__(self, width, height, color):

        self.width = width
        self.height = height
        self.color = color

        self.surf = pygame.surface.Surface((width, height))
        self.surf.fill(self.color)
        self.rect = self.surf.get_rect()

        self.position = vec(WINDOW_WIDTH // 2, WINDOW_HEIGHT - PADDLE_BOTTOM_PADDING)
        self.velocity = vec()
        self.acceleration = vec()

    def draw(self, window):
        print(self.velocity.length())
        pygame.draw.rect(window, self.color, self.rect)

    def paddle_input(self, balls, keys):
        if keys[pygame.K_d]:
            self.acceleration.x += PADDLE_ACCELERATION

        if keys[pygame.K_a]:
            self.acceleration.x += -PADDLE_ACCELERATION

        if keys[pygame.K_SPACE]:
            for ball in balls:
                ball.throw()

    def reset(self):
        self.position = vec(WINDOW_WIDTH // 2, WINDOW_HEIGHT - PADDLE_BOTTOM_PADDING)
        self.velocity = vec()
        self.acceleration = vec()

    def update_rect(self):
        self.rect.center = self.position

    def limit_velocity(self):
        if self.velocity.length() >= PADDLE_SPEED_LIMIT:
            self.velocity.scale_to_length(PADDLE_SPEED_LIMIT)

        if abs(self.velocity.x) < 0.05: # Halt to stop if velocity smaller that value
            self.velocity.x = 0

    def update(self, balls, keys):
        self.acceleration *= 0
        self.paddle_input(balls, keys)

        self.velocity += self.acceleration
        self.limit_velocity()

        self.position += self.velocity

        if self.position.x + self.width // 2 >= WINDOW_WIDTH:
            self.position.x = WINDOW_WIDTH - self.width // 2
            self.velocity.x *= -0.85 # Bounces of edge

        elif self.position.x - self.width // 2 <= 0:
            self.position.x = 0 + self.width // 2
            self.velocity.x *= -0.85 # Bounces of edge

        self.velocity *= PADDLE_FRICTION
        self.update_rect()
        