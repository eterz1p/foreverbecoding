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

        self.damp = 0.7
        self.mass = choice([1, 10, 5, 3])
        self.bounce_limit = 5
        self.mouse_follow_rate = 5
        self.grabbed = False

    def grab_check(self, mouse_pos, left_mouse_pressed):
        
        if left_mouse_pressed and self.rect.collidepoint(mouse_pos):
            self.grabbed = True
        elif not left_mouse_pressed:
            self.grabbed = False

    def apply_forces(self, total_force):
        self.acceleration += total_force

    def update(self, gravity_force, mouse_pos, left_mouse_pressed):

        # update grabbed
        self.grab_check(mouse_pos, left_mouse_pressed)

        # reset and apply forces to acceleration
        self.acceleration *= 0

        if self._in_air() and not self.grabbed:
            self.acceleration += gravity_force
        if self.grabbed:
            self.acceleration += self._mouse_grab(mouse_pos) / self.mass

        # update ball pos and vel based on acc
        self.velocity += self.acceleration
        self.position += self.velocity

        self.check_boundaries()
        self._limit_speed()
        self._center_rect()

    def _center_rect(self):
        self.rect.center = self.position

    def _in_air(self):
        return self.position.y < WINDOW_HEIGHT - self.radius

    def _limit_speed(self):
        if self.velocity.length() >= DEFAULT_TOP_SPEED:
            self.velocity.scale_to_length(DEFAULT_TOP_SPEED)

    def check_boundaries(self):
        if self.position.y >= WINDOW_HEIGHT - self.radius:
            self.position.y = WINDOW_HEIGHT - self.radius

            if abs(self.velocity.y) < self.bounce_limit and not self.grabbed:
                self.velocity *= 0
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

    def _mouse_grab(self, mouse_pos):
        mouse_vector = pygame.math.Vector2(mouse_pos[0], mouse_pos[1])
        vector_to_mouse = (mouse_vector - self.position)
        if vector_to_mouse.length() > 0.01:
            vector_to_mouse = vector_to_mouse.normalize() * self.mouse_follow_rate
        return vector_to_mouse










# import pygame
# from settings import WINDOW_WIDTH, WINDOW_HEIGHT, DEFAULT_TOP_SPEED, GRAVITY_FACTOR
# from random import uniform, choice

# vec = pygame.math.Vector2
# GRAVITY = (vec(0, 1) * GRAVITY_FACTOR)

# class Ball:
#     def __init__(self, position, radius, color):
        
#         self.position = vec(position)
#         self.velocity = vec()
#         self.acceleration = vec()
#         self.wind_vector= vec(uniform(-1, 1), 0) * 0.3

#         self.radius = radius
#         self.color = color
#         self.border_color = (0, 0, 0)
#         self.border_width = 5

#         self.rect = pygame.Rect(
#             self.position[0] - self.radius,
#             self.position[1] - self.radius,
#             self.radius * 2,
#             self.radius * 2,
#         )

#         self.damp = choice([0.2, 0.4, 0.1, 0.6])
#         self.mouse_follow_rate = 0.2
#         self.grabbed = False

#     def apply_forces(self, *forces):
#         total_force = vec()
#         for force in forces:
#             total_force += force
#         self.acceleration += total_force

#     def apply_drag(self):
#         drag_coefficient = 0.01
#         self.acceleration += -self.velocity * drag_coefficient

#     def update(self, mouse_pos, left_mouse_pressed, dt):

#         self.grabbed_ball(mouse_pos, left_mouse_pressed) # check if ball grabbed
 
#         # Reset acceleration and apply forces
#         self.acceleration *= 0

#         if self._in_air():
#             self.apply_forces(GRAVITY, self.wind_vector)
#         else:
#             self.apply_forces(self.wind_vector)

#         if self.acceleration.y == 0 and self.acceleration.x != 0:
#             self.acceleration.x *= 0.5
#             if abs(self.acceleration.x) < 0.2:
#                 self.acceleration.x = 0

#         self.velocity += self.acceleration
#         self.position += self.velocity

#         # check boundries and apply bounce
#         if self.position.y >= WINDOW_HEIGHT - self.radius:
#             self.position.y = WINDOW_HEIGHT - self.radius

#             # ground friction stuff
#             self.velocity.x *= 0.5
#             if abs(self.velocity.x) < 1:
#                 self.velocity.x = 0

#             # gravity stuff
#             if abs(self.velocity.y) < 5:
#                 self.velocity.y = 0
#             else:
#                 self.velocity.y *= -1 * self.damp

   
#         if self.position.y <= 0 + self.radius:
#             self.position.y = 0 + self.radius
#             self.velocity.y *= -1 * self.damp

#         if self.position.x >= WINDOW_WIDTH - self.radius:
#             self.position.x = WINDOW_WIDTH - self.radius
#             self.velocity.x *= -1 * self.damp

#         if self.position.x <= 0 + self.radius:
#             self.position.x = 0 + self.radius
#             self.velocity.x *= -1 * self.damp

#         self._limit_speed()
#         self._center_rect()

#     def _limit_speed(self):
#         if self.velocity.length() >= DEFAULT_TOP_SPEED:
#             self.velocity.scale_to_length(DEFAULT_TOP_SPEED)

#     def _center_rect(self):
#         self.rect.center = self.position

#     def draw(self, window):
#         pygame.draw.circle(window, self.color, self.position, self.radius)
#         pygame.draw.circle(window, self.border_color, self.position, self.radius, self.border_width)

#     def grabbed_ball(self, mouse_pos, left_mouse_pressed):
        
#         if left_mouse_pressed and self.rect.collidepoint(mouse_pos):
#             self.grabbed = True
#         elif not left_mouse_pressed:
#             self.grabbed = False

#         return self.grabbed
        
#     def _in_air(self):
#         return self.position.y < WINDOW_HEIGHT - self.radius
    
#     def _mouse_follow(self, mouse_pos):
#         if self.grabbed:
#             mouse_vector = pygame.math.Vector2(mouse_pos[0], mouse_pos[1])
#             vector_to_mouse = (mouse_vector - self.position)
#             if vector_to_mouse.length() > 0.01:
#                 vector_to_mouse = vector_to_mouse.normalize() * self.mouse_follow_rate
#             return vector_to_mouse

                


















# class PhysicsBody:
#     def __init__(self, position, acceleration, top_speed=DEFAULT_TOP_SPEED):

#         self.position = pygame.math.Vector2(position)
#         self.velocity = pygame.math.Vector2()
#         self.acceleration = pygame.math.Vector2(acceleration)
#         self.gravity = pygame.math.Vector2(0, 9.81).normalize() * 0.02

#         self.top_speed = top_speed
#         self.is_gravity = False

#     def apply_gravity(self):
#         if self.is_gravity:
#             self.acceleration += self.gravity
        

#     def update_physics(self):
#         self.apply_gravity()
#         self.acceleration += self.velocity * -0.01
#         self.velocity += self.acceleration
#         self.position += self.velocity + 0.5 * self.acceleration
#         self.limit_speed()

#     def update_acceleration(self, new_acceleration, multiply_factor):
#         self.acceleration = new_acceleration * multiply_factor

#     def limit_speed(self):
#         if self.velocity.length() >= self.top_speed:
#             self.velocity.scale_to_length(self.top_speed)

# class Ball(PhysicsBody):
#     def __init__(self, position, radius, color, acceleration=(0, 0), top_speed=DEFAULT_TOP_SPEED):
#         super().__init__(position, acceleration, top_speed)

#         self.radius = radius
#         self.color = color
#         self.border_color = (0, 0, 0)
#         self.border_width = 5

#         self.rect = pygame.Rect(
#             self.position[0] - self.radius,
#             self.position[1] - self.radius,
#             self.radius * 2,
#             self.radius * 2,
#         )

#         self.bounce = False
#         self.mouse_follower = True

#     def update(self, mouse_pos):
#         self.ball_behaviour(mouse_pos)
#         self.update_physics()
#         self.rect.center = self.position

#     def _mouse_follow(self, mouse_pos):
#         if self.mouse_follower:
#             mouse_vector = pygame.math.Vector2(mouse_pos[0], mouse_pos[1])
#             vector_to_mouse = (mouse_vector - self.position)
#             if vector_to_mouse.length() > 0.01:
#                 vector_to_mouse = vector_to_mouse.normalize()
#             self.update_acceleration(vector_to_mouse, multiply_factor=0.2)

#     def ball_behaviour(self, mouse_pos):
#         self._wrap()
#         self._mouse_follow(mouse_pos)

#     def _wrap(self):
#         if not self.bounce:
#             if self.position.x - self.radius >= WINDOW_WIDTH:
#                 self.position.x = 0 - self.radius

#             elif self.position.x <= 0 - self.radius:
#                 self.position.x = WINDOW_WIDTH + self.radius

#             if self.position.y - self.radius >= WINDOW_HEIGHT:
#                 self.position.y = 0 - self.radius

#             elif self.position.y <= 0 - self.radius:
#                 self.position.y = WINDOW_HEIGHT + self.radius

#     def draw(self, window):
#         pygame.draw.circle(window, self.color, self.position, self.radius)
#         pygame.draw.circle(window, self.border_color, self.position, self.radius, self.border_width)



