import pygame
from gameobject import GameObject
from physicsutils import scale_vector
from settings import *

class Ball(GameObject):
    def __init__(self, size, color, position):
        super().__init__(size, color, position)

        self.max_speed = BALL_SPEED_LIMIT
        self.is_caught = False

    def update(self, paddle: object):
        if self.is_caught:
            self._stick_to_paddle(paddle)
        else:
            self.object_position_update()
            self._wall_collisions()
            
        self.object_update_rect()

    def apply_force(self, velocity: pygame.math.Vector2) -> None:
        self.velocity = velocity

    def set_caught_state(self, is_caught: bool):
        self.is_caught = is_caught

    def _stick_to_paddle(self, paddle: object):
        self.position = paddle.position - vec(0, (self.size[0] + 2))
        
    def _wall_collisions(self):
        space_to_wall = self.size[0] // 2
            
        if self.position.x <= space_to_wall: # left wall
            self.position.x = space_to_wall
            self.velocity.reflect_ip(REFLECTION_NORMALS['4'])

        if self.position.x >= WINDOW_WIDTH - space_to_wall: # right wall
            self.position.x = WINDOW_WIDTH - space_to_wall
            self.velocity.reflect_ip(REFLECTION_NORMALS['3'])

        if self.position.y <= space_to_wall: # upper wall
            self.position.y = space_to_wall
            self.velocity.reflect_ip(REFLECTION_NORMALS['2'])

        if self.position.y >= WINDOW_HEIGHT - space_to_wall: # lower wall for tests only
            self.position.y = WINDOW_HEIGHT - space_to_wall
            self.velocity.reflect_ip(REFLECTION_NORMALS['1'])    