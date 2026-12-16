import pygame
from collision_utils import side_collision_return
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
        
        self.caught_balls = []
        self.is_colliding = False

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)

    def paddle_input(self, keys):
        if keys[pygame.K_d]:
            self.acceleration.x += PADDLE_ACCELERATION

        if keys[pygame.K_a]:
            self.acceleration.x += -PADDLE_ACCELERATION

        if keys[pygame.K_SPACE]:
            for ball in self.caught_balls:
                ball.throw(self)

    def _update_caught_balls(self, all_balls):
        self.caught_balls = [ball for ball in all_balls if ball.is_caught]

    def reset(self):
        self.position = vec(WINDOW_WIDTH // 2, WINDOW_HEIGHT - PADDLE_BOTTOM_PADDING)
        self.velocity = vec()
        self.acceleration = vec()

    def update_rect(self):
        self.rect.center = self.position

    def limit_velocity(self):
        if self.velocity.length() >= PADDLE_SPEED_LIMIT:
            self.velocity.scale_to_length(PADDLE_SPEED_LIMIT)

        if abs(self.velocity.x) < 0.45: # Halt to stop if velocity smaller that value
            self.velocity.x = 0

    def _ball_collisions(self, collision_side):
        if collision_side not in ('right', 'left'):
            return

        self.velocity = vec()


    def handle_collisions_v2(self, obstacle):
        if not self.rect.colliderect(obstacle):
            self.is_colliding = False
            return
        
        if not self.is_colliding:

            # handles specific collision
            collision_side = side_collision_return(self, obstacle)
            self._ball_collisions(collision_side)

            self.is_colliding = True

    def update(self, all_balls, keys):
        self.acceleration *= 0
        self.paddle_input(keys)

        self.velocity += self.acceleration
        self.limit_velocity()

        self.position += self.velocity

        # limit movement to edges and handle bounces
        if self.position.x + self.width // 2 >= WINDOW_WIDTH:
            self.position.x = WINDOW_WIDTH - self.width // 2
            self.velocity.x *= -0.85 # Bounces of edge

        elif self.position.x - self.width // 2 <= 0:
            self.position.x = 0 + self.width // 2
            self.velocity.x *= -0.85 # Bounces of edge

        for ball in all_balls:
            self.handle_collisions_v2(ball)

        self.velocity *= PADDLE_FRICTION
        self.update_rect()
        self._update_caught_balls(all_balls)
