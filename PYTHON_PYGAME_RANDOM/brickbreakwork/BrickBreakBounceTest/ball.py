import pygame
from collision_utils import side_collision_return
from settings import WINDOW_HEIGHT, WINDOW_WIDTH, BALL_START_SPEED, BALL_SPEED_LIMIT, BALL_LAUNCH_ANGLE, BALL_SPEEDUP_ANGLE, BALL_HIT_SPEED
vec = pygame.math.Vector2

OBSTACLE_REFLECTION_NORMALS = {'top': vec(0, -1),
                               'bottom': vec(0, 1),
                               'left': vec(-1, 0),
                               'right': vec(1, 0)}

class Ball:
    def __init__(self, size, color, velocity, pos, spawned=False):

        self.size = size
        self.color = color
        self.surf = pygame.surface.Surface((self.size, self.size))
        self.surf.fill(self.color)
        self.rect = self.surf.get_rect()

        self.position =  vec(pos)
        self.last_position_without_collision = vec() # test
        self.velocity = velocity if spawned else vec()

        if spawned:
            self.velocity.scale_to_length(BALL_START_SPEED)

        self.wall_speedup = False
        self.wall_speedup_value = 1.005

        self.is_caught = not spawned
        self.is_colliding = False
        self.current_speed = None

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)

    def speed_limiter(self):
        if self.velocity.length() >= BALL_SPEED_LIMIT:
            self.velocity.scale_to_length(BALL_SPEED_LIMIT)

    def update_current_speed(self):
        self.current_speed = self.velocity.length()

    def _set_initial_velocity(self, paddle):
        self.velocity = vec(0, -1)     
        if paddle.velocity.x > 0:
            self.velocity.rotate_ip(-BALL_LAUNCH_ANGLE)
        elif paddle.velocity.x < 0:
            self.velocity.rotate_ip(BALL_LAUNCH_ANGLE)

        self.velocity.scale_to_length(BALL_START_SPEED)

    def throw(self, paddle):
        if not self.is_caught:
            return
        
        self._set_initial_velocity(paddle)
        self.is_caught = False
        
    def update_rect(self):
        self.rect.center = self.position

    def update(self, paddle):
        if self.is_caught:
            self.position = paddle.position - (0, (self.size + 2)) # locks the ball position with paddle position :D

        else:
            self.speed_limiter()
            
            self.position += self.velocity

            self.wall_hits()
            self.handle_collisions_v2(paddle)

        self.update_current_speed()
        print(self.velocity)
        self.update_rect()

    def _ball_speed(self):
        return self.velocity.length()

    def _velocity_after_collision(self, obstacle):
        new_vector = vec(0, -1)

        if self._is_paddle_max_speed(obstacle):

            angle = BALL_SPEEDUP_ANGLE if obstacle.velocity.x > 0 else -BALL_SPEEDUP_ANGLE
            new_vector.rotate_ip(angle)
            new_vector.scale_to_length(BALL_HIT_SPEED)

            return new_vector

        new_vector = self.velocity.copy()

        if self._ball_speed() >= BALL_HIT_SPEED: # when ball is max speed in this case

            angle = -BALL_LAUNCH_ANGLE if self.velocity.x > 0 else BALL_LAUNCH_ANGLE
            new_vector.scale_to_length(BALL_START_SPEED)
            new_vector.reflect_ip(OBSTACLE_REFLECTION_NORMALS['top'])
            new_vector.rotate_ip(angle)

        else:
            new_vector.reflect_ip(OBSTACLE_REFLECTION_NORMALS['top'])

        return new_vector

    def _is_paddle_max_speed(self, obstacle):
        return obstacle.velocity.length() >= 3.8

    def _paddle_collision_v2(self, obstacle, collision_side):
        if collision_side in ('top', 'bottom'):
            self.velocity = self._velocity_after_collision(obstacle)

        elif collision_side in ('right', 'left'): # Makes the ball slide down of the side collisions
            self.velocity = vec(0, 1)
            self.velocity.scale_to_length(self.current_speed)

    def handle_collisions_v2(self, obstacle):
        if not self.rect.colliderect(obstacle):
            self.is_colliding = False
            self.last_position_without_collision = self.position.copy()   
            return
        
        if not self.is_colliding:
            # updates rect position to last pos without collision
            self.position = self.last_position_without_collision
            self.update_rect()

            # handles specific collision
            collision_side = side_collision_return(self, obstacle)
            self._paddle_collision_v2(obstacle, collision_side)

            self.is_colliding = True

    def _wall_bounce_speedup(self):
        if not self.wall_speedup:
            return        
        self.velocity *= self.wall_speedup_value
                      
    def wall_hits(self):
        if self.position.x <= 0 + self.size // 2: # left wall
            self.position.x = 0 + self.size // 2
            self.velocity.reflect_ip(OBSTACLE_REFLECTION_NORMALS['right'])
            self._wall_bounce_speedup()

        if self.position.x >= WINDOW_WIDTH - self.size // 2: # right wall
            self.position.x = WINDOW_WIDTH - self.size // 2
            self.velocity.reflect_ip(OBSTACLE_REFLECTION_NORMALS['left'])
            self._wall_bounce_speedup()

        if self.position.y <= 0 + self.size // 2: # upper wall
            self.position.y = 0 + self.size // 2
            self.velocity.reflect_ip(OBSTACLE_REFLECTION_NORMALS['bottom'])
            self._wall_bounce_speedup()

        if self.position.y >= WINDOW_HEIGHT - self.size // 2: # lower wall for tests only
            self.position.y = WINDOW_HEIGHT - self.size // 2
            self.velocity.reflect_ip(OBSTACLE_REFLECTION_NORMALS['top'])          
            self._wall_bounce_speedup()