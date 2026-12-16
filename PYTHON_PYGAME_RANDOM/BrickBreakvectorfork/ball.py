import pygame
from brick import Brick
from settings import WINDOW_HEIGHT, WINDOW_WIDTH, BALL_SPEED_LIMIT
import math
vec = pygame.math.Vector2

class Ball:
    def __init__(self, size, color):

        self.size = size
        self.color = color
        self.surf = pygame.surface.Surface((self.size, self.size))
        self.surf.fill(self.color)
        self.rect = self.surf.get_rect()

        self.position =  vec()
        self.velocity = vec()

        self.catched = True
        self.is_colliding = False

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)

    def reset(self, paddle):
        self.position = paddle.position - (0, (self.size + 2))
        self.velocity = vec()
        self.catched = True

    def throw(self):
        if self.catched:
            self.velocity = vec(0.5, -0.7).normalize() # set initial velocity
            self.catched = False

    def speed_limiter(self):
        if self.velocity.length() >= BALL_SPEED_LIMIT:
            self.velocity.scale_to_length(BALL_SPEED_LIMIT)

    def update_rect(self):
        self.rect.center = self.position

    def update(self, paddle, bricks):

        if self.catched:
            self.position = paddle.position - (0, (self.size + 2)) # 2 gives ball some space to paddle

        else:
            self.velocity.scale_to_length(BALL_SPEED_LIMIT)
            self.speed_limiter()

            self.position += self.velocity

            self.wall_hits()
            self.ball_collisions(paddle, bricks)
            
        # print(f'velocity:{self.velocity}, position{self.position}') # tempsss

        self.update_rect()

    def wall_hits(self):
        if self.position.x <= 0 + self.size // 2: # left wall
            self.position.x = 0 + self.size // 2
            self.velocity.x *= -1

        if self.position.x >= WINDOW_WIDTH - self.size // 2: # right wall
            self.position.x = WINDOW_WIDTH - self.size // 2
            self.velocity.x *= -1

        if self.position.y <= 0 + self.size // 2: # upper wall
            self.position.y = 0 + self.size // 2
            self.velocity.y *= -1

        if self.position.y >= WINDOW_HEIGHT - self.size // 2: # lower wall for tests only
            self.position.y = WINDOW_HEIGHT - self.size // 2
            self.velocity.y *= -1

    def return_collision(self, paddle, bricks):
        collided_brick_index = self.rect.collidelist(bricks)
        if self.rect.colliderect(paddle.rect):
            return paddle

        elif collided_brick_index != -1:
            return bricks[collided_brick_index]

        return False

    def ball_collisions(self, paddle, bricks):
        collided_object = self.return_collision(paddle, bricks)
        if collided_object:
            if isinstance(collided_object, Brick):
                collided_object.hit()
            if not self.is_colliding:
                collision_side = self.determine_collision_side(collided_object)

                if collision_side in ('top', 'bottom'):
                    self.velocity.y *= -1

                elif collision_side in ('right', 'left'):
                    self.velocity *= -1

                self.is_colliding = True

        else:
            self.is_colliding = False

    def determine_collision_side(self, obstacle):
        # Calculate overlap distances
        self.vector_collision_side(obstacle)
        left_overlap = abs(self.rect.right - obstacle.rect.left)
        right_overlap = abs(self.rect.left - obstacle.rect.right)
        top_overlap = abs(self.rect.bottom - obstacle.rect.top)
        bottom_overlap = abs(self.rect.top - obstacle.rect.bottom)
        
        # Find the smallest overlap - that's our collision side
        min_overlap = min(left_overlap, right_overlap, top_overlap, bottom_overlap)
        
        if min_overlap == top_overlap:
            return 'top'
        elif min_overlap == bottom_overlap:
            return 'bottom'
        elif min_overlap == left_overlap:
            return 'left'
        elif min_overlap == right_overlap:
            return 'right'
        
    def vector_collision_side(self, obstacle):
        obstacle_up_facing_vec = vec(0, -1)
        ball_to_obstacle = obstacle.position - self.position
        ball_to_obstacle.normalize_ip()
        cos_theta = ball_to_obstacle.dot(obstacle_up_facing_vec)
        angle = math.acos(cos_theta)
        print(math.degrees(angle))

