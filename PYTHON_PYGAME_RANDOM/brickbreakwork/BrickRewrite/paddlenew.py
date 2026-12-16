import pygame
from gameobject import GameObject
from physicsutils import *
from settings import *

class Paddle(GameObject):
    def __init__(self, size, color, position):
        super().__init__(size, color, position)

        self.acceleration_force = PADDLE_ACCELERATION
        self.max_speed = PADDLE_SPEED_LIMIT
        self.friction = PADDLE_FRICTION
        self.bounce_value = PADDLE_BOUNCE
        self.dead_zone = PADDLE_VELOCITY_DEADZONE

        self.caught_balls = []
        self.launch_angle = INITIAL_LAUNCH_ANGLE
        self.throw_strength = PADDLE_THROW_STRENGTH

    def update(self, keys, all_balls: list):
        self.object_reset_acceleration()

        if keys:
            self._paddle_input(keys)

        self.object_velocity_update()
        self._limit_velocity()
        self.object_position_update()
        self._apply_friction()

        self._wall_collisions()
        self._object_to_object_collision(all_balls)
        self.object_update_rect()
        self._update_caught_balls(all_balls)

    def throw_vector(self):
        throw_vector = vec(0, -1)

        if abs(self.acceleration.x) == 0: # if stationary
            return scale_vector(throw_vector, self.throw_strength)

        # if moving left or right
        angle = self.launch_angle if self.acceleration.x > 0 else -self.launch_angle
        return rotate_and_scale(throw_vector, angle, self.throw_strength)

    def _paddle_input(self, keys):
        if keys[pygame.K_d]:
            self._apply_force(self.acceleration_force)

        if keys[pygame.K_a]:
            self._apply_force(-self.acceleration_force)

        if keys[pygame.K_SPACE]:
            for ball in self.caught_balls:
                ball.apply_force(self.throw_vector())
                ball.set_caught_state(False)

    def _update_caught_balls(self, all_balls: list):
        self.caught_balls = [ball for ball in all_balls if ball.is_caught]
    
    def _apply_force(self, force):
        self.acceleration.x += force
   
    def _apply_friction(self):
        self.velocity *= self.friction

    def _wall_collisions(self):
        # limit movement to edges and handle bounces
        space_to_wall = self.size[0] // 2

        if self.position.x + space_to_wall >= WINDOW_WIDTH:
            self.position.x = WINDOW_WIDTH - space_to_wall
            self._bounce_of_wall()

        elif self.position.x - space_to_wall <= 0:
            self.position.x = space_to_wall
            self._bounce_of_wall()

    def _object_to_object_collision(self, all_balls): # Todo
        for ball in all_balls:
            self.handle_collisions_v2(ball)

    def handle_collisions_v2(self, obstacle): # Todo
        if not self.object_check_collision(obstacle):
            self.is_colliding = False
            self.last_position_without_collision = self.position.copy()   
            return
        
        if not self.is_colliding:
            # updates rect position to last pos without collision
            self.position = self.last_position_without_collision
            self.object_update_rect()

            # handles specific collision
            collision_side = return_collision_side(self, obstacle)
            if collision_side in ('left, right'):
                self.acceleration_force *= 0

            self.is_colliding = True

    def _bounce_of_wall(self):
        self.velocity.x *= -self.bounce_value

    def _limit_velocity(self):
        if self.object_velocity_length() >= self.max_speed: # Cap at max speed
            self.velocity = scale_vector(self.velocity, self.max_speed)

        if abs(self.velocity.x) < self.dead_zone: # Halt to stop if velocity smaller that value
            self.object_reset_velocity()